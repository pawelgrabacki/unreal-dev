# unrealdev

Unreal Engine 5 sandbox for projects, prototypes and experiments.

## Requirements

- Unreal Engine 5.x (Epic Games Launcher)
- Visual Studio 2022 with the **Game development with C++** workload, or JetBrains Rider
- [Git LFS](https://git-lfs.com/): binary assets (`.uasset`, `.umap`) are stored with it

## Getting started

```bash
git lfs install   # once per machine
git clone https://github.com/pawelgrabacki/unrealdev.git
cd unrealdev
git lfs pull
```

1. Right-click `unrealdev.uproject` and choose **Generate Visual Studio project files**. Solution and project files aren't in the repo.
2. Open the `.uproject` in Unreal Engine.
3. If it asks to rebuild modules, click **Yes**.

## Structure

```
unrealdev/
├── Config/                  # project settings (.ini)
├── Content/                 # assets and maps
├── Source/                  # C++ code
├── Plugins/                 # project plugins (Source/ and Content/ only)
├── unrealdev.uproject
├── .gitignore
├── CHANGELOG.md
├── DEVLOG.md
├── LICENSE
└── README.md
```

## What's not tracked

`.gitignore` excludes everything the engine or IDE can regenerate:

- **Engine output:** `Binaries/`, `Build/`, `DerivedDataCache/`, `Intermediate/`, `Saved/`
- **Plugin build output:** `Plugins/**/Binaries/`, `Plugins/**/Intermediate/`
- **IDE files:** Visual Studio (`*.sln`, `*.vcxproj`, `.vs/`), Rider (`.idea/`), VS Code (`.vscode/`), Xcode
- **Packaged builds:** `Packaged/`, `Archive/`, `*.pdb`, `*.apk`, `*.aab`, `*.ipa`
- **OS files:** `.DS_Store`, `Thumbs.db`, `Desktop.ini`

## Releases

Test builds are published on the [Releases](https://github.com/pawelgrabacki/unrealdev/releases) page as they're made. Packaged builds aren't committed to the repo.

## Changelog and devlog

- [CHANGELOG.md](CHANGELOG.md): version history
- [DEVLOG.md](DEVLOG.md): development notes and progress

## License

See [LICENSE](LICENSE).