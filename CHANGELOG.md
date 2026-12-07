# Changelog

## 2.0.9

A quiet release: a lighter SEQ and two small changes. Patches saved with 2.0.7 or 2.0.8 load and play as they did, with the exceptions under Changed.

### Changed

**EOC in reverse.** A SEQ walking backwards now fires its EOC when it wraps from step one round to the last step, and no longer when it arrives on step one. If a patch used the old start-of-cycle pulse to trigger something in reverse, that pulse has moved to the wrap.

**The swap menu opens on Cmd alone** (Ctrl on Windows and Linux). Alt is left to Rack, whose Alt-click pans the rack, and Cmd-D duplicates as it does in Rack.

### Faster

The SEQ's walk skips work it can prove has no effect, and a step with one voice no longer pays for the code that sounds several. A rig of SEQs costs about what it did in 2.0.7, with 2.0.8's features. The sound is identical.

## 2.0.8

Mostly ideas from the forum thread and the YouTube comments: steps that jump and fire, the SEQ's pulse jack by choice, a bigger MIX, a POLY you can plug into and pull from row by row, a unipolar ATN, and a long list of fixes. Patches saved with 2.0.7 load and play as they did.

### New

**Steps that jump and fire.** Every step a SEQ walks, a CV, CRV, TRG, QNT or ATN, has two small arrows beside each of its jacks. IN is SET (as before) or JUMP: a trigger sends the SEQ's playhead to that step on its next clock, at once if no clock runs. OUT is OUT (the step's value, as before) or TRG: a trigger as a playhead lands on the step. A plain click on the arrows sets the whole block, Cmd-click (Ctrl on Windows and Linux) just that step. A jump fed by a step's own trigger takes the place of that step, as on most hardware sequencers, so a cable from step 8's OUT to step 3's IN loops steps 3 to 7. A TRG the walk never leaves fires its trigger once a cycle. With a poly cable, channel n jumps or fires for playhead n. Left on their defaults, the variants cost no CPU.

**The SEQ's pulse jack, EOC, STEP or TIE.** The jack over OUT is now set by its arrows: EOC once a cycle, STEP on every step, or TIE, a trigger only when the step changes to another voltage, so an envelope fires only on a new note. Before, only a cable in PHASE turned it to STEP; a 2.0.7 patch with PHASE cabled loads at STEP, as it played.

**The TRG has one mode for pulses or gates.** The leftmost TRG of a SEQ's block sets the whole block to pulses or held gates from its corner, and the SEQ's OUT reads as a gate while its block holds gates. A SEQ walking a TRG whose steps a cable sets decides each hit exactly, so one SEQ's gates can set another's pattern with no ghost or lost hit.

**The MIX grows to 64 channels**, from bonded sources, a poly cable, or as many stacked cables as rows; past fifteen the rows share the same height. A MIX saved on 15 or 32 rows loads onto its 64.

**The POLY's rows are jacks.** Hold Cmd (Ctrl) over a POLY to reveal each row's jack and drag a single channel out of it, mono. A cable carried over a row with a channel lands on the jack it needs, and a row's own input replaces that channel. A cabled row's plug shows without Cmd and unplugs with a plain drag; the bar either side switches the row, and a row left out shows a faint line.

**A unipolar ATN.** The title's arrows switch the ATN between BI and UNI, where the window runs from the offset to the gain. Over a keyboard, + sets the floor note and x the top, say a root at C3 and a sequence that never goes below it.

**Free rate both ways.** The rate pie now goes below x1 too, down to /1.99, counter-clockwise.

**Atomic Help** in every module's right-click menu links to that module's page of the manual and to the tutorial at its chapter.

### Changed

A SEQ in ONCE no longer previews a member held under the mouse; only PREVIEW does. Randomize now rolls what a rig plays and never what it is made of, on the ATN, CRV, POLY, MIX and SEQ.

### Fixed

SEQ: a SEQ ringing on a still jack, and a false edge at a SEQ's start under a turn; EOC fires every cycle where a step's IN is cabled, and no EOC fires when the clock is pulled on step one; a block reshaped while it plays (members added or removed, a direction turned, a rate changed, under PHASE or in ONCE) keeps its step and strikes no stray trigger; a STEP typed while driven jumps there; a slew time typed is one undo, and "0.2 s" reads as seconds.

CLK: in hertz, the readout and the pitch follow the mean of the cable's gaps and a pitch that moved in the last second; the HZ screen's double click honours the V/OCT gain; a PPQN chosen while paused pulses at once after RUN.

QNT: a quantized chain left a semitone short; a CV under QNT ATN takes the note nearest the pitch before the offset moves it.

ATN: a poly cable in the gain or offset jack is honoured channel by channel in every job; a boosted gain is held at x1 over notes, and a gain stroke begun boosted stops at x10; a lit ATN walked by a SEQ previews under the hand; ATNs in a long row settle before the first sound.

CV and CRV: a NaN or infinity into IN reads as 0 V rather than +10 V; a REC take is placed exactly; a pulled cable shows what it left from the first frame; a CRV chain's curve stays drawn when its last screen scrolls out of view; a CRV point's field takes no typed value where it takes no drag; a RIG scene keeps a CRV start that its IN holds.

TRG: rings added under a held gate fire nothing, and a ring blooms as it fires whatever lit it.

POLY and MIX: a recoloured IN cable reaches the CVs a POLY feeds at once; a POLY or MIX pulled out of its rig drops its source menu at once and gets it back when bonded again; a quick second Shift or Cmd click on a MIX row keeps its level.

RIG: scenes saved by 2.0.7 recall as they did; a duplicated or pasted RIG finds its own modules; undo keeps the scenes whole, and the note's undo is its own; with SCENE patched a bank change is heard at once; the patch's rig path on Windows.

GAP: a GAP made from a patch, a rig or a paste opens faded.

## 2.0.7

Steadier on Windows, a little lighter on the CPU, and fixes for the RIG's file paths and the quantizer.

## 2.0.5

No crash or freeze when loading rigs with several engine threads, and lower CPU.

## 2.0.4

The fourth beta. A bracket drag keeps sequencers in step, and modules join only when both sides agree. The MIX's hints fit their tooltip, and eight factory rigs have their pendulum and oversampling settings corrected.

## 2.0.0

The first public release of Atomic: SEQ, CLK, QNT, CV, CRV, ATN, TRG, POLY, MIX, RIG and GAP.
