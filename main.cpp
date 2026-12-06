#include "raylib.h"

const int WIDTH = 800;
const int HEIGHT = 800;

// Game board
char board[3][3];

// Player scores
int player1Score = 0;
int player2Score = 0;
int drawScore = 0;

// Game variables
char currentPlayer = 'X';
char winner = ' ';
bool gameOver = false;
bool scoreUpdated = false;

// Colors
Color bg = {18, 25, 43, 255};
Color panel = {30, 41, 65, 255};
Color blue = {50, 190, 255, 255};
Color orange = {255, 165, 65, 255};
Color white = {245, 245, 245, 255};
Color gray = {155, 165, 180, 255};
Color green = {70, 210, 145, 255};

// Board coordinates
const int START_X = 200;
const int START_Y = 310;
const int CELL_SIZE = 115;


// Reset the board
void ResetBoard()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
        }
    }

    currentPlayer = 'X';
    winner = ' ';
    gameOver = false;
    scoreUpdated = false;
}


// Check who won
char CheckWinner()
{
    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] != ' ' &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j])
        {
            return board[0][j];
        }
    }

    // Check first diagonal
    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return board[0][0];
    }

    // Check second diagonal
    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return board[0][2];
    }

    return ' ';
}


// Check whether the board is full
bool IsBoardFull()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
            {
                return false;
            }
        }
    }

    return true;
}


// Update player scores
void UpdateScore()
{
    if (scoreUpdated)
        return;

    if (winner == 'X')
    {
        player1Score++;
    }
    else if (winner == 'O')
    {
        player2Score++;
    }
    else
    {
        drawScore++;
    }

    scoreUpdated = true;
}


// Check game status
void CheckGameStatus()
{
    winner = CheckWinner();

    if (winner != ' ')
    {
        gameOver = true;
        UpdateScore();
    }
    else if (IsBoardFull())
    {
        winner = 'D';
        gameOver = true;
        UpdateScore();
    }
}


// Draw everything on screen
void DrawGame()
{
    BeginDrawing();

    ClearBackground(bg);

    DrawText("TIC TAC TOE", 260, 25, 38, white);
    DrawText("HUMAN VS HUMAN", 310, 75, 18, gray);

    // Scoreboard
    DrawRectangleRounded(
        {70, 115, 660, 95}, 0.15f, 10, panel
    );

    DrawText("PLAYER 1 (X)", 120, 130, 18, blue);
    DrawText("PLAYER 2 (O)", 515, 130, 18, orange);

    DrawText(TextFormat("%d", player1Score),
             170, 160, 30, white);

    DrawText(TextFormat("%d", player2Score),
             565, 160, 30, white);

    DrawText(TextFormat("DRAWS: %d", drawScore),
             345, 160, 20, green);

    // Game status panel
    DrawRectangleRounded(
        {170, 230, 460, 55}, 0.2f, 10, panel
    );

    if (gameOver)
    {
        if (winner == 'X')
        {
            DrawText("PLAYER 1 WON!", 305, 247, 25, green);
        }
        else if (winner == 'O')
        {
            DrawText("PLAYER 2 WON!", 305, 247, 25, orange);
        }
        else
        {
            DrawText("IT'S A DRAW!", 325, 247, 25, white);
        }
    }
    else
    {
        if (currentPlayer == 'X')
        {
            DrawText("PLAYER 1 TURN - X", 300, 247, 25, blue);
        }
        else
        {
            DrawText("PLAYER 2 TURN - O", 300, 247, 25, orange);
        }
    }

    // Draw the game board
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            int x = START_X + j * CELL_SIZE;
            int y = START_Y + i * CELL_SIZE;

            DrawRectangleRounded(
                {(float)x, (float)y,
                 (float)CELL_SIZE - 8,
                 (float)CELL_SIZE - 8},
                0.12f, 8, panel
            );

            if (board[i][j] == 'X')
            {
                DrawText("X", x + 32, y + 20, 70, blue);
            }
            else if (board[i][j] == 'O')
            {
                DrawText("O", x + 28, y + 20, 70, orange);
            }
        }
    }

    // New round button
    DrawRectangleRounded(
        {200, 690, 185, 45}, 0.2f, 8, blue
    );

    DrawText("NEW ROUND", 225, 703, 20, bg);

    // Reset scores button
    DrawRectangleRounded(
        {415, 690, 185, 45}, 0.2f, 8, orange
    );

    DrawText("RESET SCORES", 430, 703, 18, bg);

    DrawText("Player 1: X | Player 2: O",
             270, 755, 17, gray);

    EndDrawing();
}


// Main function
int main()
{
    InitWindow(WIDTH, HEIGHT, "Tic Tac Toe - Human vs Human");

    SetTargetFPS(60);

    ResetBoard();

    // Main game loop
    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            // Button positions
            Rectangle newRound = {200, 690, 185, 45};
            Rectangle resetScores = {415, 690, 185, 45};

            // New round button
            if (CheckCollisionPointRec(mouse, newRound))
            {
                ResetBoard();
            }

            // Reset scores button
            else if (CheckCollisionPointRec(mouse, resetScores))
            {
                player1Score = 0;
                player2Score = 0;
                drawScore = 0;

                ResetBoard();
            }

            // Player clicks on the board
            else if (!gameOver)
            {
                for (int i = 0; i < 3; i++)
                {
                    for (int j = 0; j < 3; j++)
                    {
                        Rectangle cell = {
                            (float)(START_X + j * CELL_SIZE),
                            (float)(START_Y + i * CELL_SIZE),
                            (float)CELL_SIZE - 8,
                            (float)CELL_SIZE - 8
                        };

                        if (CheckCollisionPointRec(mouse, cell)
                            && board[i][j] == ' ')
                        {
                            // Place current player's symbol
                            board[i][j] = currentPlayer;

                            // Check winner or draw
                            CheckGameStatus();

                            // Switch turns
                            if (!gameOver)
                            {
                                if (currentPlayer == 'X')
                                {
                                    currentPlayer = 'O';
                                }
                                else
                                {
                                    currentPlayer = 'X';
                                }
                            }

                            break;
                        }
                    }
                }
            }
        }

        DrawGame();
    }

    CloseWindow();

    return 0;
}