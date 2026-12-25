# Keybind Changer (Geode mod, Geometry Dash 2.2091)

This is the **source code**. It must be built into a `.geode` file before the game can load it.

## Build with GitHub (no installs)
1. Create a new repository on github.com.
2. Upload everything in this folder, **including the hidden `.github` folder**. If your upload skips it, use "Add file > Create new file", name it `.github/workflows/build.yml`, and paste in the contents.
3. Open the **Actions** tab and run **Build Geode Mod**.
4. Download the **Build Output** artifact and unzip it to get `you.keybind-changer.geode`.

## Build on a computer
Install the Geode CLI and SDK (6.1.0), then run `geode build` in this folder.

## Install
Put the `.geode` file in `geode/mods` in your Geometry Dash folder and restart.

## Use
Geode menu > Keybind Changer > settings. Add a key to any action.

Keys are added to the game's own keys. Restart, practice, checkpoint and pause work in levels only, not editor playtest.

To show your name, change `id` and `developer` in `mod.json`.

## If the build fails
Open the failed job in Actions and copy the first line containing `error`.
