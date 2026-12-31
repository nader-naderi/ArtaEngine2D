# Arta Engine 2D

A historical native C++/SFML game framework experiment, demonstrated through a Tic-Tac-Toe prototype rather than a general-purpose production engine.

## Architecture tour

- [Game.cpp](SFML/Game.cpp) — window creation and a fixed-step update loop with an accumulated timestep and bounded frame delta.
- [StateMachine.cpp](SFML/StateMachine.cpp) — deferred stack-based state transitions (replace, pause, resume, initialize).
- [AssetManager.cpp](SFML/AssetManager.cpp) — named texture and font loading/storage.
- [GameState.cpp](SFML/GameState.cpp) — grid presentation, input and gameplay state in the example game.
- [main.cpp](SFML/main.cpp) — the demonstration entry point.

The engineering value is the separation of the application loop, state transitions, resource handling and game-specific behavior. It shows an early exploration of C++ application architecture and SFML.

## Build and status

The [Visual C++ project](SFML/SFML.vcxproj) targets Windows, the v142 toolset and Win32/x64 configurations. Its include and library paths reference the bundled `External/SFML` directory. Open the Visual Studio solution with a compatible C++ toolchain, match the SFML binaries to the architecture/configuration and preserve the relative `Resources/res` paths.

No build, tests or release were verified in this documentation review. The repository includes third-party SFML dependencies; their licenses remain separate from any project-authored code. This is a legacy learning prototype.
