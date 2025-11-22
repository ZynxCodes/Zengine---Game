#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

// Forward declaration for any hypothetical window structure
struct Window;

/**
 * @brief Represents a single entity in the game world.
 * * In a real engine, this would be an Entity-Component-System (ECS) or similar,
 * but here it's a simple placeholder for game objects.
 */
class GameObject
{
public:
    virtual ~GameObject() = default;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    // Add position, scale, rotation, etc., here.
};

/**
 * @brief The core class managing the game lifecycle.
 */
class GameEngine
{
public:
    // Constants
    const float FIXED_TIMESTEP = 1.0f / 60.0f; // 60 updates per second

    GameEngine();
    ~GameEngine();

    /**
     * @brief Initializes the engine (window, graphics context, resources).
     * @return true if initialization succeeded, false otherwise.
     */
    bool initialize();

    /**
     * @brief Starts the main game loop.
     */
    void run();

    /**
     * @brief Signals the engine to shut down.
     */
    void quit();

private:
    bool isRunning;
    Window *mainWindow;                    // Placeholder for window management
    std::vector<GameObject *> gameObjects; // List of active game objects

    /**
     * @brief Handles user input (keyboard, mouse, window events).
     */
    void processInput();

    /**
     * @brief Updates the game state using a fixed time step.
     * @param deltaTime The time elapsed since the last update call.
     */
    void update(float deltaTime);

    /**
     * @brief Draws the current game state to the screen.
     */
    void render();

    /**
     * @brief Cleans up resources before engine shutdown.
     */
    void cleanup();
};

#endif // GAMEENGINE_H