#include <SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include <iostream>
#include <ctime>
#include <cstring>

using namespace std;
using namespace sf;

const int cell_size = 8;
const int screen_resize = 4;
const int columns = 10;
const int rows = 20;
int clearedlines = 0;
int increasespeed = 0;

// Function to generate a new tetromino index (0-6)
int generateNewTetromino() {
    return rand() % 7;
}

// Initialize the game grid (0 means empty, other values represent different tetrominos)
int grid[rows][columns] = { 0 };

// Function to rotate tetromino 90 degrees clockwise
void rotateTetrominoClockwise(int tetromino[4][4]) {
    int temp[4][4];
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            temp[j][3 - i] = tetromino[i][j];
        }
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            tetromino[i][j] = temp[i][j];
        }
    }
}

// Function to rotate tetromino 90 degrees counterclockwise
void rotateTetrominoCounterclockwise(int tetromino[4][4]) {
    int temp[4][4];
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            temp[3 - j][i] = tetromino[i][j];
        }
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            tetromino[i][j] = temp[i][j];
        }
    }
}

// Function to check collision
bool checkCollision(int tetromino[4][4], Vector2f position) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (tetromino[i][j] == 1) {
                int x = position.x / cell_size + j;
                int y = position.y / cell_size + i;
                if (x < 0 || x >= columns || y < 0 || y >= rows || grid[y][x] != 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Function to clear complete lines and shift the grid down
int clearCompleteLines() {
    int linescleared = 0;
    for (int i = 0; i < rows; i++) {
        bool lineComplete = true;
        for (int j = 0; j < columns; j++) {
            if (grid[i][j] == 0) {
                lineComplete = false;
                break;
            }
        }

        if (lineComplete) {
            linescleared++;
            // Move all rows above this one down
            for (int k = i; k > 0; k--) {
                for (int l = 0; l < columns; l++) {
                    grid[k][l] = grid[k - 1][l];
                }
            }
            // Clear the top row
            for (int l = 0; l < columns; l++) {
                grid[0][l] = 0;
            }
        }
    }
    return linescleared;
}

int main()
{
    srand(time(0)); // Seed for random number generation

    Music music;


    if (!music.openFromFile("C:\\Users\\GT\\Desktop\\Haziq\\Game\\tetris\\tetris\\music.ogg"))
    {
        std::cout << "Error loading music file" << std::endl;
        return -1;
    }
    music.play();

    // Create a window with a size of 320x480 pixels
    RenderWindow window(VideoMode(cell_size * columns * screen_resize, cell_size * rows * screen_resize), "Tetris");
    window.setView(View(FloatRect(0, 0, cell_size * columns, cell_size * rows)));
    // Set the window's vertical sync to true to avoid screen tearing
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

    // Tetromino shapes
    int tetromino[7][4][4] = {
        {
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {1, 1, 0, 0},
            {1, 1, 0, 0}
        },
        {
            {0, 0, 0, 0},
            {1, 0, 0, 0},
            {1, 1, 0, 0},
            {1, 0, 0, 0}
        },
        {
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {1, 1, 1, 1}
        },
        {
            {0, 0, 0, 0},
            {0, 1, 0, 0},
            {0, 1, 0, 0},
            {1, 1, 0, 0}
        },
        {
            {0, 0, 0, 0},
            {1, 0, 0, 0},
            {1, 0, 0, 0},
            {1, 1, 0, 0}
        },
        {
            {0, 0, 0, 0},
            {1, 0, 0, 0},
            {1, 1, 0, 0},
            {0, 1, 0, 0}
        },
        {
            {0, 0, 0, 0},
            {0, 1, 0, 0},
            {1, 1, 0, 0},
            {1, 0, 0, 0}
        }
    };

    // Tetromino colors
    Color tetrominoColors[7] = {
        Color::Red, Color::Blue, Color::Cyan, Color::Magenta, Color::Yellow, Color::White, Color::Green
    };

    RectangleShape cell(Vector2f(cell_size - 1, cell_size - 1));
    Vector2f tetrominoposition((columns / 2 - 2) * cell_size, 0.f);

    RectangleShape matrix_cell(Vector2f(cell_size - 1, cell_size - 1));
    matrix_cell.setFillColor(Color::Transparent);
    matrix_cell.setOutlineColor(Color::White);
    matrix_cell.setOutlineThickness(0.5f);

    // Generate the first tetromino
    int currentTetromino = generateNewTetromino();
    float basespeed = 1.f;
    float speed = basespeed;
    Clock clock;

    while (window.isOpen())
    {
        sf::Event event;
        float elapsedTime = clock.restart().asSeconds(); // Get elapsed time since last frame
        tetrominoposition.y += speed * elapsedTime * cell_size;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Left)
                {
                    tetrominoposition.x -= cell_size;
                    if (checkCollision(tetromino[currentTetromino], tetrominoposition))
                    {
                        tetrominoposition.x += cell_size; // Undo move
                    }
                }
                if (event.key.code == Keyboard::Right)
                {
                    tetrominoposition.x += cell_size;
                    if (checkCollision(tetromino[currentTetromino], tetrominoposition))
                    {
                        tetrominoposition.x -= cell_size; // Undo move
                    }
                }
                if (event.key.code == Keyboard::Down)
                {
                    speed = 10.f;
                }
                if (event.key.code == Keyboard::X)
                {
                    int originalTetromino[4][4];
                    memcpy(originalTetromino, tetromino[currentTetromino], sizeof(originalTetromino));
                    rotateTetrominoClockwise(tetromino[currentTetromino]);
                    if (checkCollision(tetromino[currentTetromino], tetrominoposition))
                    {
                        memcpy(tetromino[currentTetromino], originalTetromino, sizeof(originalTetromino)); // Undo rotation
                    }
                }
                if (event.key.code == Keyboard::Z)
                {
                    int originalTetromino[4][4];
                    memcpy(originalTetromino, tetromino[currentTetromino], sizeof(originalTetromino));
                    rotateTetrominoCounterclockwise(tetromino[currentTetromino]);
                    if (checkCollision(tetromino[currentTetromino], tetrominoposition))
                    {
                        memcpy(tetromino[currentTetromino], originalTetromino, sizeof(originalTetromino)); // Undo rotation
                    }
                }
            }
            else if (event.type == Event::KeyReleased)
            {
                if (event.key.code == Keyboard::Down)
                {
                    speed = basespeed;
                }
            }
        }

        // Check for collision with the bottom of the grid or other tetrominos
        bool landed = false;
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                if (tetromino[currentTetromino][i][j] == 1)
                {
                    // Check if we've hit the bottom of the grid
                    if (tetrominoposition.y + (i + 1) * cell_size >= cell_size * rows)
                    {
                        landed = true;
                        break;
                    }

                    // Check if we've landed on another tetromino
                    int gridX = (tetrominoposition.x / cell_size) + j;
                    int gridY = (tetrominoposition.y / cell_size) + i + 1;

                    if (grid[gridY][gridX] != 0)
                    {
                        landed = true;
                        break;
                    }
                }
            }
            if (landed) break;
        }

        // If the tetromino has landed, transfer its cells to the grid and generate a new tetromino
        if (landed)
        {
            for (int i = 0; i < 4; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (tetromino[currentTetromino][i][j] == 1)
                    {
                        int gridX = (tetrominoposition.x / cell_size) + j;
                        int gridY = (tetrominoposition.y / cell_size) + i;
                        grid[gridY][gridX] = currentTetromino + 1; // Store the tetromino index + 1
                    }
                }
            }

            int linescleared = clearCompleteLines();
            clearedlines += linescleared;



            // Increase speed logic
            increasespeed += linescleared; // Accumulate lines cleared

            // Increase base speed if needed
            if (increasespeed >= 5)
            {
                basespeed += 2.f;
                increasespeed -= 5; // Reset increasespeed counter
            }

            currentTetromino = generateNewTetromino();
            tetrominoposition = Vector2f((columns / 2 - 2) * cell_size, 0.f); // Reset position for the new tetromino


            // Check for game over condition

            for (int j = 0; j < columns; ++j)
            {
                if (grid[0][j] != 0) {
                    window.close();
                    cout << "GAME OVER!!! " << endl;
                    cout << "lines cleared = " << clearedlines << endl;
                    //cout << "base speed " << basespeed;
                }
            }
        }



        window.clear(sf::Color::Black);

        // Draw the matrix grid
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                matrix_cell.setPosition(j * cell_size, i * cell_size);
                window.draw(matrix_cell);
            }
        }

        // Draw the landed tetrominos
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                if (grid[i][j] != 0)
                {
                    cell.setFillColor(tetrominoColors[grid[i][j] - 1]); // Set the color based on tetromino index
                    cell.setPosition(j * cell_size, i * cell_size);
                    window.draw(cell);
                }
            }
        }

        // Draw the current tetromino
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                if (tetromino[currentTetromino][i][j] == 1)
                {
                    cell.setFillColor(tetrominoColors[currentTetromino]); // Set the color based on current tetromino
                    cell.setPosition(j * cell_size + tetrominoposition.x, i * cell_size + tetrominoposition.y);
                    window.draw(cell);
                }
            }
        }

        window.display();
    }



    return 0;
}