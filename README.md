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

**Verified engineering evidence (2026-12-31):** [post-merge CI on `6ce979f`](https://github.com/nader-naderi/ArtaEngine2D/actions/runs/52946287539) passed the C++17 portable state-machine regression suite, Windows Release x86 build with MSVC v143, and Linux SFML application startup in a virtual display for eight seconds. The latter verifies startup and resource loading, not full gameplay or an interactive Windows smoke test. A distributed release has not been verified. The repository includes third-party SFML dependencies; their licenses remain separate from any project-authored code. This is a legacy learning prototype.

## Reproduce the focused regression

With a C++17 compiler, from the repository root:

```sh
g++ -std=c++17 -Wall -Wextra -Werror -I SFML SFML/StateMachine.cpp tests/state_machine.cpp -o state_machine_tests
./state_machine_tests
```

For the tested Linux application build, install SFML development libraries, compile `g++ -std=c++17 SFML/*.cpp -o arta -lsfml-graphics -lsfml-window -lsfml-system` and launch the resulting executable from the `SFML` directory so relative resources resolve. See [the CI workflow](.github/workflows/portfolio-hardening.yml) for exact toolchains and the bounded virtual-display startup check.

The historical engine architecture is preserved in commits; recent AI-assisted verification focuses on deferred transition safety and reproducibility.
