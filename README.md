 <p align="center">
  <img src="./logo.png" alt="PIB logo" width="160">
</p>

<h1 align="center">
 <a href="https://github.com/nitrormx0/predictiveinputbuffer">Predictive Input Buffer</a>
</h1>

<p align="center">
  A Geometry Dash mod that helps with slightly early inputs. It compares your immediate trajectory with a few short delays and can postpone a press or release if the simulation predicts better survival.
</p>

---

| Requirement | Version |
| --- | --- |
| Geometry Dash | 2.2091 |
| Geode | 6.0.0 |
| Platform | Windows x64, Android ARM32 and ARM64 |

## Controls

On Windows, press **F6** during a level to cycle through the buffer stages.

| Stage | Max delay | Max delay in wave |
| --- | ---: | ---: |
| 1 (default) | 2 ticks | 2 ticks |
| 2 | 4 ticks | 4 ticks |
| 3 | 8 ticks | 8 ticks |
| 4 | 16 ticks | 8 ticks |
| Off | 0 ticks | 0 ticks |

Release buffering applies to wave and robot. Ship bypasses the buffer. The console logs the selected stage and delayed inputs.

## Mod settings (Android)

Open **Geode → Predictive Input Buffer → Settings**. Use the arrows on **Buffer Ticks (Normal / Wave)** to choose 2 / 2 (default), 4 / 4, 8 / 8, 16 / 8, or Off. Turn on **In-game Debug Log** to see the most recent delayed input while playing.

## Install

Close Geometry Dash, extract `ai.predictivebuffer.geode` from the artifact ZIP, and place it in `Geometry Dash/geode/mods`. Launch the game and look for **Predictive Input Buffer** in Geode.

## Build with GitHub Actions

1. Push the project files to the repository root, including `.github/workflows/build.yml`.
2. Open **Actions** and choose **Build Predictive Input Buffer**. The workflow runs on push. You can also select **Run workflow** once the workflow is on the default branch.
3. Open a successful run and download **predictive-input-buffer-win64** from **Artifacts**.

## Need help?

Enter the discord by clicking this link:
[Discord Server](https://discord.gg/yNrWyDvEkW )

## Credits

- **lilWC** - Original mod
- **@n1tr0rmx_** (Discord) - Port to Geometry Dash 2.2091, Android version and bug fixes.


## Android builds

Download **predictive-input-buffer-Android64** or **predictive-input-buffer-Android32** from a successful Actions run. Pick the build that matches your Geometry Dash/Geode installation. Extract the `.geode` and install it through Geode.
