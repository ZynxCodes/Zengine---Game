#include "GameEngine.h"

/**
 * @brief The main entry point of the application.
 */
int main(int argc, char *argv[])
{
    // Create an instance of the game engine
    GameEngine engine;

    // Initialize the engine
    if (!engine.initialize())
    {
        std::cerr << "FATAL ERROR: Engine initialization failed. Exiting." << std::endl;
        return 1;
    }

    // Run the game loop
    engine.run();

    // The program exits cleanly after the run loop finishes
    return 0;
}