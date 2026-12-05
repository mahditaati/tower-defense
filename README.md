# Tower Defense

[![build](https://github.com/mahditaati/tower-defense/actions/workflows/build.yml/badge.svg)](https://github.com/mahditaati/tower-defense/actions/workflows/build.yml)

A tower defense game in C++20 with SFML. Drones come in waves along a path,
and the player places towers next to the path to stop them before they reach the end.
It started as a team project for the Advanced Programming course at the University of Tehran (Spring 2025).

![screenshot](docs/screenshot.png)

## What is implemented

- The map is read from `grid.txt`: `S` start, `F` finish, `O` path, `-` free cell for towers.
  At a crossroad the drones always go straight.
- Waves are set in `src/waveConfigs.h`: number of drones of each type and a random gap
  between two drones. The order of drones in a wave is random.
  The next wave starts a few seconds after the last drone of the previous wave is gone.
- Drones
  - **Normal**: dies with one hit
  - **Pregnant**: when it dies, two normal drones come out of it at the same place
- Towers (click a tower in the right panel, then click a free cell; right click cancels)
  - **Normal**: shoots the closest drone in its range
  - **Ice**: freezes the closest drone that is not frozen yet, for a few seconds
  - **Bomb**: shoots at the drone that has the most drones around it and kills
    every drone in the blast radius
- Coins for every drone killed, and towers cost coins. Towers the player cannot buy are shown in grey.
- Health goes down when a drone reaches the end. The game shows a win or lose screen.
- Background music.

All game numbers (costs, ranges, speeds, rewards, health) are constants in `src/general.h`.

## Build and run

Requires a C++20 compiler, `make` and SFML 2.6.

Ubuntu:

```bash
sudo apt install libsfml-dev
make
./tower-defense
```

macOS (Homebrew):

```bash
brew install sfml@2
make SFML_DIR=$(brew --prefix sfml@2)
./tower-defense
```

Run it from the repo folder, because it reads `grid.txt` and `assets/` from the current folder.

## Files

- `src/topLevel.*`: game loop, events, win and lose screen, music
- `src/gameBoard.*`: map, window, side panel, buying and placing towers, path finding
- `src/attack.*`: drones and waves
- `src/defenders.*`: towers, their shooting rules and the bullets in flight
- `src/bullet.*`: one bullet that follows its target
- `src/dancingCoin.*`: coin animation, coins, health and wave text
- `src/waveConfigs.h`: attack plan (structure given by the course)
- `src/general.h`: game constants and asset paths

## Assets

- Bullet and bomb images (`normalBullet.png`, `iceBullet.png`, `bomb.png`) come from the course's starter files.
- Font: BigBlueTerm437 Nerd Font, (c) 2015 VileR, licensed under CC BY-SA 4.0.
- The background music was made for this repo.

## Team

- [mahditaati](https://github.com/mahditaati)
- [shahdad1385](https://github.com/shahdad1385)
