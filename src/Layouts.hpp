// Atomic, a VCV Rack plugin. Copyright (C) 2026 Jakub Ciupinski.
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <jansson.h>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

/** Saves from a public release load and play as they did (his ruling of
2 December 2026; the routine is notes/craft/compat.md). Two rules keep it so.

Ids are frozen at a release: a param, input or output keeps its id and its
name for good, a new one is appended, a retired one keeps its slot hidden
and is never reused (sim/releasedids.hpp holds every id to
harness/released/<version>/ids.json). So a save never needs its ids mapped.

A meaning that moves is first given a new id instead, appended, whose
default is what the release did, so its saves need nothing. Only where no
plain default can say it, the
rare case, is a step here: a small pure function
taking one module's saved JSON from layout N to N+1, in its model's chain.
Every member writes `"layout"` (`SAVE_LAYOUT`) beside its params; none is
layout 0. The one runner, `Member::upgradeOlderSave`, runs a model's steps
from the layout it was saved in, once, on the first frame the module stands
(a step may need what a save cannot hold, which of its jacks have a cable,
and Rack loads the cables after the modules, or whether it stands in a
reader's block, which waits for the first wake: `Around`),
and reads the result back as part of the load. Nothing else in the plugin
knows an older save. */
namespace rig {

const int SAVE_LAYOUT = 3;

namespace layouts {

/** What a step may need that a save cannot hold, read once the module
stands: which of its inputs have a cable, a bit each, and whether a reader
reads it as a member of its block (-1 until a wake has said, which the
runner waits for). */
struct Around {
	uint64_t cabled = 0;
	int member = 0;
	bool has(int input) const { return (cabled >> input) & 1u; }
};

/** A step: one module's saved JSON taken one layout on, in place. */
using Step = void (*)(json_t* moduleJ, const Around& around);
struct Stage {
	int from;   // the layout the step reads; it writes `from + 1`
	int params; // the params a save of that layout holds, every one written
	Step step;
};

/** How many params a module's JSON holds as a save holds them, every id
from nought to the last, which is what Rack writes of a module, or -1 where
it holds some and not others, as a description a test builds does, naming
only the params it sets. Only a save is read in an older layout: anything
else is today's. */
inline int savedParams(json_t* paramsJ) {
	if (!json_is_array(paramsJ))
		return -1;
	const int n = (int)json_array_size(paramsJ);
	std::vector<bool> seen((size_t)n, false);
	size_t i;
	json_t* pJ;
	json_array_foreach(paramsJ, i, pJ) {
		json_t* idJ = json_object_get(pJ, "id");
		const int id = idJ ? (int)json_integer_value(idJ) : (int)i;
		if (id < 0 || id >= n || seen[(size_t)id])
			return -1;
		seen[(size_t)id] = true;
	}
	return n;
}
/** Param `id` of a saved module, or null where the save holds none. */
inline json_t* savedParam(json_t* moduleJ, int id) {
	size_t i;
	json_t* pJ;
	json_array_foreach(json_object_get(moduleJ, "params"), i, pJ) {
		json_t* idJ = json_object_get(pJ, "id");
		if ((idJ ? (int)json_integer_value(idJ) : (int)i) == id)
			return pJ;
	}
	return nullptr;
}
inline void setSaved(json_t* moduleJ, int id, float v) {
	json_t* pJ = savedParam(moduleJ, id);
	if (!pJ) {
		pJ = json_object();
		json_object_set_new(pJ, "id", json_integer(id));
		json_array_append_new(json_object_get(moduleJ, "params"), pJ);
	}
	json_object_set_new(pJ, "value", json_real(v));
}

// The steps. Each names the ids as the layout it reads saved them, which
// frozen ids keep true.

/** SEQ, 0 to 1: its pulse jack sent STEP while PHASE (input 4) was cabled
and EOC otherwise, decided live, until the jack's choice became param 13;
so a save without param 13 and with PHASE cabled is set to STEP (1). */
inline void seqStepUnderPhase(json_t* moduleJ, const Around& a) {
	if (!savedParam(moduleJ, 13) && a.has(4))
		setSaved(moduleJ, 13, 1.f);
}

/** TRG, 0 to 1: in 2.0.7 a block pulsed its lit steps whatever param 0
said, param 0 being the rings' mode alone, and joining a SEQ had turned it
off; param 0 is now the TRG's one mode, the block's too, so a save that
stood in a block is put in pulse (1). */
inline void trgBlockPulsed(json_t* moduleJ, const Around& a) {
	if (a.member > 0)
		setSaved(moduleJ, 0, 1.f);
}
/** TRG, 1 to 2: the dev builds of 2 December 2026 kept a block's mode in
param 19 apart from param 0, the rings' alone; param 0 is now the one mode,
so a save that stood in a block takes param 19's value; 19 is read no more,
and is put back to its own default, the slot being IN's variant since,
SET (0), so the block's mode is never read as JUMP. */
inline void trgOneMode(json_t* moduleJ, const Around& a) {
	json_t* blockJ = savedParam(moduleJ, 19);
	if (a.member > 0 && blockJ)
		setSaved(moduleJ, 0, (float)json_number_value(json_object_get(blockJ, "value")));
	if (blockJ)
		setSaved(moduleJ, 19, 0.f);
}

/** CV, CRV and TRG, 2 to 3: the dev builds of 1 to 3 December 2026 offered
a third variant on a step's jacks, MUX, withdrawn before any release; a
save holding it takes the nearest variant left, OUT's MUX (2) as TRG (1)
and IN's MUX (2) as SET (0), since a cable meant to set the step still
sets it. `out` and `in` are the variants' ids, which the three models
number apart. */
template <int out, int in>
inline void stepNoMux(json_t* moduleJ, const Around&) {
	json_t* outJ = savedParam(moduleJ, out);
	if (outJ && json_number_value(json_object_get(outJ, "value")) >= 2.0)
		setSaved(moduleJ, out, 1.f);
	json_t* inJ = savedParam(moduleJ, in);
	if (inJ && json_number_value(json_object_get(inJ, "value")) >= 2.0)
		setSaved(moduleJ, in, 0.f);
}

/** A model's chain, in order. */
inline std::vector<Stage> chainOf(const std::string& model) {
	if (model == "SEQ")
		return {{0, 13, seqStepUnderPhase}};
	if (model == "TRG")
		return {{0, 19, trgBlockPulsed}, {1, 20, trgOneMode}, {2, 21, stepNoMux<20, 19>}};
	if (model == "CV")
		return {{2, 4, stepNoMux<2, 3>}};
	if (model == "CRV")
		return {{2, 7, stepNoMux<5, 6>}};
	return {};
}
/** The steps a module's saved JSON owes: those from the layout it names
(none named is 0) on, taken only from a save, which holds every param its
layout had and none it had not. Ids are only appended, so a save of a layout
holds no more params than the first step from it reads: a JSON holding more,
a description naming every param of today's module with no layout beside
them, is no save of the layout it names and owes none, as a description
holding only the params it sets owes none. */
inline std::vector<Stage> owed(const std::string& model, json_t* moduleJ) {
	json_t* lJ = json_object_get(moduleJ, "layout");
	const int layout = json_is_integer(lJ) ? (int)json_integer_value(lJ) : 0;
	const int saved = savedParams(json_object_get(moduleJ, "params"));
	std::vector<Stage> out;
	for (const Stage& s : chainOf(model)) {
		if (s.from < layout)
			continue;
		if (out.empty() && saved > s.params)
			break;
		if (saved >= s.params)
			out.push_back(s);
	}
	return out;
}
/** `moduleJ` taken through the steps it owes, its `"layout"` today's in the
same stroke, so no step can run on it twice. */
inline void upgrade(const std::vector<Stage>& steps, json_t* moduleJ, const Around& a) {
	for (const Stage& s : steps)
		s.step(moduleJ, a);
	json_object_set_new(moduleJ, "layout", json_integer(SAVE_LAYOUT));
}

/** A RIG's scene of one module, saved in `layout`, taken through the steps
its model's chain owes, as that module's own save was at the load: the
params the layout held go through the chain as a save of them would, `a`
being where the module stands now, and what the steps set is written back
over the scene's values, its settings after them left alone. So a scene
recalled plays as the release recalled it, a TRG of a block in pulse and a
SEQ under PHASE on STEP. Run by the RIG once every module its scenes name
has taken its own steps and stands (`Rig::upgradeScenes`). */
inline void sceneUpgrade(const std::string& model, int layout, std::vector<float>& values, const Around& a) {
	int held = -1;
	for (const Stage& s : chainOf(model))
		if (s.from >= layout) {
			held = s.params;
			break;
		}
	if (held < 0 || (int)values.size() < held)
		return;
	// A value JSON cannot hold, an infinity a scene may carry (a scene's
	// recall takes it as the default), goes in as nought; only what a step
	// wrote comes back, so it is never read back as one.
	json_t* moduleJ = json_object();
	json_object_set_new(moduleJ, "layout", json_integer(layout));
	json_t* paramsJ = json_array();
	std::vector<double> in((size_t)held);
	for (int i = 0; i < held; i++) {
		const float v = values[(size_t)i];
		in[(size_t)i] = std::isfinite(v) ? (double)v : 0.0;
		json_t* pJ = json_object();
		json_object_set_new(pJ, "id", json_integer(i));
		json_object_set_new(pJ, "value", json_real(in[(size_t)i]));
		json_array_append_new(paramsJ, pJ);
	}
	json_object_set_new(moduleJ, "params", paramsJ);
	upgrade(owed(model, moduleJ), moduleJ, a);
	size_t i;
	json_t* pJ;
	json_array_foreach(paramsJ, i, pJ) {
		const int id = (int)json_integer_value(json_object_get(pJ, "id"));
		const double v = json_number_value(json_object_get(pJ, "value"));
		if (id >= 0 && id < (int)values.size() && (id >= held || v != in[(size_t)id]))
			values[(size_t)id] = (float)v;
	}
	json_decref(moduleJ);
}

/** RIG, 0 to 1, the one step whose module is not a member: a scene holds a
module's params by index and then its scene settings, and a SEQ's grew a
param (13, the pulse jack) before its setting, so a layout-0 scene of a SEQ,
14 long, is given EOC (0) at 13. A scene names its modules by id alone, so
it is told by its length, which no other module 2.0.7 had shares (QNT 371,
TRG 19, POLY 17, CLK 9 or 6, CRV 5, ATN 4, CV 2, MIX 48). And 1 to 2, as
`trgOneMode` for a save: a TRG's layout-1 scene, twenty long, the only one
that length, holds the block's mode at 19, on by default, and the slot is
IN's variant since, so it is put to SET (0) and never recalled as JUMP.
Called where a scene is read from a RIG's state or a rig file. */
inline void sceneFrom(int layout, std::vector<float>& values) {
	if (layout < 1 && values.size() == 14)
		values.insert(values.begin() + 13, 0.f);
	if (layout < 2 && values.size() == 20)
		values[19] = 0.f;
}

} // namespace layouts
} // namespace rig
