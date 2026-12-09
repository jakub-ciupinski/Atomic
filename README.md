# Atomic

A plugin of eleven modules for [VCV Rack 2](https://vcvrack.com), the free virtual modular synthesizer.

<p align="center">
  <a href="https://atomic-modular.com">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset=".github/media/hero-rails-dark.webp">
      <source media="(prefers-color-scheme: light)" srcset=".github/media/hero-rails-light.webp">
      <img src=".github/media/hero-rails-light.webp" alt="Atomic modules on Rack's rails pushed together one by one until they bond into a sequencer that plays">
    </picture>
  </a>
</p>

Atomic modules bond on contact. Push them edge to edge and they work as one module of your own making: sequencers, complex LFOs, multi-segment envelopes, generative machines, sound synthesis and more, as simple or as wild as you like. Every module also works alone, patched with cables like any other.

## The manual

Everything is in the manual at [atomic-modular.com](https://atomic-modular.com). Every module has its own full guide there, in pictures and short animations, and beside them are a step-by-step walk through your first rig and the forty-one factory rigs that come with Atomic.

## Install

Atomic is free in the [VCV Library](https://library.vcvrack.com/Atomic). Add it there while logged in to your VCV account, and Rack installs it the next time it starts (or at once, from Library > Update all in Rack's menu).

### A build by hand

A test build from [Releases](https://github.com/jakub-ciupinski/Atomic/releases), ahead of the Library, goes in by hand:

1. In Rack, choose Help > Open user folder. Inside it is a folder Rack made for your computer, named `plugins-` and the platform: `plugins-mac-arm64` (a Mac with Apple silicon, M1 or later), `plugins-mac-x64` (an Intel Mac, or Rack running under Rosetta), `plugins-win-x64` or `plugins-lin-x64`. That folder, not the user folder itself, is where Atomic goes.
2. Open Releases and download the `.vcvplugin` file from the newest release whose name ends as that folder's does. It is under Assets; the two Source code archives beside it are the code, not something Rack can load.
3. Put the file, as it is, into that folder: don't unzip it or rename it. Rack 2.5 or later is needed. The folders are:
   - Mac with Apple silicon: `~/Library/Application Support/Rack2/plugins-mac-arm64/`
   - Intel Mac: `~/Library/Application Support/Rack2/plugins-mac-x64/`
   - Windows: `C:\Users\<you>\AppData\Local\Rack2\plugins-win-x64\`
   - Linux: `~/.local/share/Rack2/plugins-lin-x64/`
4. Quit Rack completely and start it again. Rack unpacks the file into a folder named `Atomic` beside it, and the modules appear in the module browser under Atomic (type Atomic in its search, or pick it under Brands).

If they don't appear, check that the file is in the `plugins-` folder rather than the user folder (Rack ignores a plugin left there), that it is the `.vcvplugin` and not a Source code archive, and that its name ends as the folder's does. Then look in `log.txt` in the user folder for a line naming Atomic: it says why Rack did not load it.

## Bugs and ideas

Report bugs and ideas in this repository's Issues. Corrections to the manual are welcome as pull requests to its pages in `docs/`. For a bug, give the Atomic and Rack versions, your operating system and the steps that show it; a patch file that shows it helps most.

## Building

Atomic builds from source against the Rack SDK: `make` at the root, with `RACK_DIR` pointing at the SDK (or a `Rack-SDK` link at the root).

## Licence

Atomic is free software under the GNU General Public License, version 3 or later; see `LICENSE.md` and `LICENSE-GPLv3.txt`. The Nunito font in `res/fonts` is under the SIL Open Font License, in `res/fonts/Nunito-LICENSE.txt`.
