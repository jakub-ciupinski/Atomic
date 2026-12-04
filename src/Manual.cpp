// Atomic, a VCV Rack plugin. Copyright (C) 2026 Jakub Ciupinski.
// SPDX-License-Identifier: GPL-3.0-or-later
#include "plugin.hpp"
#include "Look.hpp"

/** Where the manual lives, the one place it is named: each module's page is
its slug in lower case, and the mode after the hash. */
static const char* const MANUAL_URL = "https://atomic-modular.com/";

/** Each model's manual link carries the panels' mode, so Rack's own Manual
item and its F1 key open the page light or dark as the panels are. Rack reads
the link when the menu is built or the key is pressed, so it is set at once
and again whenever the switch is thrown; a frame from the first of our
widgets to step is enough, and the compare keeps the frame free. */
void keepManualMode() {
	static int was = -1;
	const int dark = rig::darkPanels();
	if (dark == was)
		return;
	was = dark;
	for (Model* m : pluginInstance->models)
		m->manualUrl = MANUAL_URL + string::lowercase(m->slug) + ".html#" + (dark ? "dark" : "light");
}

/** The films that teach the modules, one line a film, so a new film is one
line here: the name the menu gives it, its link, and where in it each
module's chapter starts, in seconds. A general film teaches the whole
system, so every module offers it, from its own chapter where it has one and
from the start where it has none; a film of one module's own lists only that
module and is offered there alone, beside the general ones. The name is ours
rather than the film's own title wherever that title may still change, so
the link never goes stale. */
struct Film {
	const char* title;
	const char* url;
	bool general;
	std::vector<std::pair<const char*, int>> chapters; // a module's slug, its chapter's start
};
static const std::vector<Film>& films() {
	static const std::vector<Film> all = {
	    {"Atomic - Sequencing Basics", "https://youtu.be/i2ZT9Pkv46U", true,
	     {{"RIG", 37}, {"SEQ", 62}, {"CV", 62}, {"CLK", 79}, {"POLY", 131}, {"ATN", 140}, {"QNT", 180}, {"TRG", 239}, {"CRV", 249}}},
	    {"The SEQ in depth", "https://youtu.be/Ztm5Zmd7Rn8", false, {{"SEQ", 0}}},
	};
	return all;
}

std::vector<FilmLink> filmsFor(const std::string& slug) {
	std::vector<FilmLink> links;
	for (const Film& f : films()) {
		int at = -1;
		for (const auto& c : f.chapters)
			if (slug == c.first)
				at = c.second;
		if (at < 0 && !f.general)
			continue;
		FilmLink l;
		l.title = f.title;
		l.url = f.url;
		if (at > 0) {
			l.url += string::f("?t=%d", at);
			l.from = string::f("from %d:%02d", at / 60, at % 60);
		}
		links.push_back(l);
	}
	return links;
}
