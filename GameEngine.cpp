#include "GameEngine.h"

// --- Placeholder Implementations ---
// Since we are not linking against SDL/GLFW/etc., we use simple printouts.
struct Window
{
    // A real window struct would hold SDL_Window* or GLFWwindow*
    bool isWindowOpen = true;
};

class SimpleCube : public GameObject
{
public:
    void update(float deltaTime) override
    {
        // Simple movement logic goes here
        // std::cout << "Cube updating with delta time: " << deltaTime << std::endl;
    }
    void render() override
    {
        // Rendering code goes here (e.g., OpenGL draw calls)
        // std::cout << "Cube rendering." << std::endl;
    }
};
// -----------------------------------

GameEngine::GameEngine() : isRunning(false), mainWindow(nullptr) {}

GameEngine::~GameEngine()
{
    // Cleanup game objects and window if they were allocated
    for (GameObject *obj : gameObjects)
    {
        delete obj;
    }
    gameObjects.clear();
    if (mainWindow)
    {
        delete mainWindow;
    }
}

bool GameEngine::initialize()
{
    std::cout << "--- Initializing Game Engine ---" << std::endl;

    // 1. Initialize Window/Context (SDL_Init, glfwInit, etc.)
    mainWindow = new Window();
    if (!mainWindow)
    {
        std::cerr << "ERROR: Failed to create window/context." << std::endl;
        return false;
    }

    // 2. Load Resources (shaders, models, textures)
    // ...

    // 3. Create initial game objects
    gameObjects.push_back(new SimpleCube());
    std::cout << "Engine initialized successfully." << std::endl;
    isRunning = true;
    return true;
}

void GameEngine::quit()
{
    std::cout << "Engine received quit signal." << std::endl;
    isRunning = false;
}

void GameEngine::run()
{
    if (!isRunning)
        return;

    // Use high-resolution clock for precise timing
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;

    TimePoint currentTime = Clock::now();
    TimePoint lastTime = currentTime;
    double accumulator = 0.0; // Time remaining for physics/game logic updates

    std::cout << "--- Starting Game Loop ---" << std::endl;

    while (isRunning && mainWindow->isWindowOpen)
    {
        currentTime = Clock::now();
        // Calculate the time elapsed since the last frame
        double frameTime = std::chrono::duration<double>(currentTime - lastTime).count();
        lastTime = currentTime;

        // Prevent frame time from being too large (e.g., if debugging breakpoint hits)
        if (frameTime > 0.25)
        {
            frameTime = 0.25;
        }

        accumulator += frameTime;

        // 1. INPUT
        processInput();

        // 2. FIXED UPDATE (Physics and Game Logic)
        // Consume accumulated time in fixed-size chunks (e.g., 60 times per second)
        while (accumulator >= FIXED_TIMESTEP)
        {
            update(FIXED_TIMESTEP);
            accumulator -= FIXED_TIMESTEP;
        }

        // 3. RENDER
        // Pass the interpolation factor (how far we are between two fixed updates)
        // float alpha = accumulator / FIXED_TIMESTEP; // For smooth rendering interpolation
        render();

        // Optional: Introduce a small sleep to prevent CPU hogging if framerate is very high
        // std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    cleanup();
    std::cout << "Game loop finished." << std::endl;
}

void GameEngine::processInput()
{
    // A real implementation would handle window events here (SDL_PollEvent, etc.)
    // For now, check if the user wants to quit
    // std::cout << "Processing input..." << std::endl;
    // Example: If (user_hits_escape_key) quit();
}

void GameEngine::update(float deltaTime)
{
    // Update all game objects using the fixed time step
    for (GameObject *obj : gameObjects)
    {
        obj->update(deltaTime);
    }
}

void GameEngine::render()
{
    // Clear screen, set up camera, draw game objects
    // std::cout << "Rendering frame..." << std::endl;
    for (GameObject *obj : gameObjects)
    {
        obj->render();
    }
}

void GameEngine::cleanup()
{
    std::cout << "Cleaning up engine resources." << std::endl;
    // Real cleanup: destroy window, shut down graphics context, free memory.
}