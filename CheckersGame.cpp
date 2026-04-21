#include <iostream>
#include <string>
#include "raylib.h"
#include <fstream>

const int BOARD_WIDTH = 800;
const int BOARD_HEIGHT = 800;
const int CELL_SIZE = 100;
const int CELL_CENTER_POS = CELL_SIZE / 2;
const int QORKI_SIZE = 30;

enum cellType {
    //You might want one more cell type.
    emptyCell,
    player1Qorki,
    player2Qorki,
    player1KingQorki,
    player2KingQorki,
    validMovecell,
};

struct Cell {
    int row;
    int col;
    int cellType;
    int cellSize = CELL_SIZE;
};

struct Qorki {
    Color qorkiColor;
    int qorkiSize = QORKI_SIZE;
    int qorkiOrientation;
};

struct Board {
    int boardWidth;
    int boardHeight;
    Color boardColor;
};

struct Game {
    Board board;
    Cell cellInfo[8][8];
    std::string playerOneName;
    std::string playerTwoName;
    int currentPlayer;

    // NEW: Track the piece currently making captures
    int cellLock;  // Lock status
    int optionsCount;
    Cell capturingPiece;
    Cell optionPiece1;  // Store first capture option
    Cell optionPiece2;  // Store second capture option
    Cell optionPiece3;  // Store third capture option (if applicable) for the king
    Cell optionPiece4; //Store four capture option(if applicable) for the king

    struct {
        int P1 = 12;
        int P2 = 12;
    }score;
};


/// @brief initializes the game
/// @param game the game to initialize
void initGame(Game& game);

/// @brief initializes the board
/// @param board the board to initialize
void initBoard(Board& board);

/// @brief draws the board based on board properties
/// @param board the board to draw
void drawBoard(Board board);

/// @brief gets the cell type based on the row and col on initialization
/// @param row,col the row and col to get the cell type
int initCellType(int row, int col);

/// @brief draw the cells based on their type
/// @param cell,board the cells to draw and the board in which the cells will be drawn
void drawCellsOnBoard(Cell cell[8][8]);

/// @brief getCellColor based on the cell type
/// @param cell the cell to get the color
Color getCellColor(Cell cell);

/// @brief draw qorki based on the cell type
/// @param cell the cell to draw the qorki on
void drawQorki(Cell cell[8][8]);

/// @brief returns qokri color based on cell type.
/// @param cell the cell to get the cell type from and determine the qorki color.
Color getQorkiColor(Cell cell);

/// @brief updates the game cellInfo array based on user click
/// @param cells the cell infos of the current game.
void updateGame(Cell cells[8][8], Game& game);

/// @brief returns the cell the user clicked on
/// @param x,y the x and y coordinates of the click
Cell getCell(int x, int y);

/// @brief moves the qorki from the selected cell to the target cell
/// @param selectedCell,targetCell,cells the selected cell, target cell and the game cell info array
void moveQorki(Cell selectedCell, Cell targetCell, Cell cells[8][8]);

/// @brief handles the qorki actions
/// @param selectedCell,targetCell,cells the selected cell, target cell and the game cell info array
void handleQorkiMove(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

/// @brief checks if a move is a legal checkers move 
/// @param selectedCell,targetCell,cells the selected cell, target cell and the game cell info array
bool isMoveValid(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

/// @brief removes the cell from the game
/// @param cell,cells the cell to remove and the game cell info array
void removeQorki(Cell cell, Cell cells[8][8]);

/// @brief removes the qorki found between selected and target cell
/// @param selected cell, target cell, cells and game
void capture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

/// @brief turn allocator between two players
/// @param game.currentPlayer
void turnchanger(Game& game);

/// @breif check for a second capture move after every capture
/// @param the selected, targeted cells, cells and game
bool checkAdditionalCapture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

/// @breif check if the condition for promotion is met
/// @param targeted cell, cells and game
void checkIsKing(Cell targetCell, Cell cells[8][8], Game& game);

/// @brief handles the king qorki actions
/// @param selectedCell,targetCell,cells the selected cell, target cell and the game cell info array
void handleKingQorkiMove(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

/// @brief checks if the actions are legal checkers move
/// @param selectedCell,targetCell,cells the selected cell, target cell and the game cell info array
bool isKingMoveValid(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);

///@brief saves the game state in a file 
///@param Game 
void saveState(Game& game);

///@brief loads previously saved game data
///@param Game
void loadGame(Game& game);

///@brief check the remaining piece's and announcess the winner
///@param Game
void checkWin(Game& game);

///@brief draws the score board and which players turn
///@param game 
void drawboardinfo(Game& game);

///@brief check for a second capture move after every king capture
///@param the selected, targeted cells, cells and game
bool checkAdditionalKingCapture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game);


// [ MAIN ]==============================================================================================================================================

int main() {

    // [ LOADING... ]

    Game game;
    char choice;
    std::cout << "Do you want to load a previously saved game? ";
    std::cin >> choice;

    // initate a new game or load up the previous
    if (choice == 'y' || choice == 'Y')
        loadGame(game);
    else
        initGame(game);

    // [ END ]

    initBoard(game.board);
    InitWindow(game.board.boardWidth, game.board.boardHeight + 40, "DAMA");

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);
        drawBoard(game.board);
        drawCellsOnBoard(game.cellInfo);
        drawQorki(game.cellInfo);
        updateGame(game.cellInfo, game);
        drawboardinfo(game);
        checkWin(game);

        EndDrawing();
    }

    // [ AUTO SAVE ]
    saveState(game);
    CloseWindow();
    return 0;
}

// [ MAIN ]==============================================================================================================================================



void initGame(Game& game)
{
    // [ NAMES ]
    std::cout << "Who wants to go first? (maximum of 7 letters) ";
    std::cin >> game.playerOneName;
    std::cout << "Who wants to go second? (maximum of 7 letters) ";
    std::cin >> game.playerTwoName;

    game.currentPlayer = 0;
    game.cellLock = 0;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            game.cellInfo[row][col].row = row;
            game.cellInfo[row][col].col = col;
            game.cellInfo[row][col].cellType = initCellType(row, col);
        }
    }
}

void initBoard(Board& board) {
    board.boardHeight = BOARD_HEIGHT;
    board.boardWidth = BOARD_WIDTH;
    board.boardColor = RAYWHITE;
}

void drawboardinfo(Game& game) {
    const char* name;

    DrawRectangle(0, BOARD_HEIGHT, BOARD_WIDTH, 40, BLACK);

    DrawText("Current player ", 10, BOARD_HEIGHT + 10, 20, GREEN);

    if (game.currentPlayer == 0) {
        name = "1";
    }
    else {
        name = "2";
    }

    DrawText(name, 180, BOARD_HEIGHT + 10, 20, GREEN);

    //The c_str() function is used in C++ with the std::string class. 
    // It returns a pointer to an array that contains a null-terminated sequence of characters representing the current value of the string.
    // This is useful when you need a C-style string (a const char*) from a C++ std::string. Here’s an example:
    DrawText(game.playerOneName.c_str(), 550, BOARD_HEIGHT + 10, 20, GREEN);
    DrawText(TextFormat("%i", game.score.P1), BOARD_WIDTH - 165, BOARD_HEIGHT + 10, 20, GREEN);

    DrawText(game.playerTwoName.c_str(), 680, BOARD_HEIGHT + 10, 20, GREEN);
    DrawText(TextFormat("%i", game.score.P2), BOARD_WIDTH - 35, BOARD_HEIGHT + 10, 20, GREEN);
}

void drawBoard(Board board) {
    DrawRectangle(0, 0, board.boardWidth, board.boardHeight, board.boardColor);
    Game game;
}

int initCellType(int row, int col) {
    bool isEvenRow = row % 2 == 0;
    bool isEvenCol = col % 2 == 0;
    if ((isEvenRow && !isEvenCol) || (!isEvenRow && isEvenCol)) {
        if (row < 3) {
            return player1Qorki;
        }
        if (row > 4) {
            return player2Qorki;
        }
    }
    return emptyCell;
}

void drawCellsOnBoard(Cell cell[8][8]) {
    for (int row = 0; row < 8; row++)
        for (int col = 0; col < 8; col++) {
            Cell currentCell = cell[row][col];
            Color cellColor = getCellColor(cell[row][col]);
            DrawRectangle(col * currentCell.cellSize, row * currentCell.cellSize, currentCell.cellSize, currentCell.cellSize, cellColor);
        }
}

Color getCellColor(Cell cell) {
    bool isEvenRow = cell.row % 2 == 0;
    bool isEvenCol = cell.col % 2 == 0;
    if ((isEvenRow && !isEvenCol) || (!isEvenRow && isEvenCol)) {
        return DARKGRAY;
    }
    return LIGHTGRAY;
}

void drawQorki(Cell cells[8][8]) {
    Qorki qorki;
    float cellCenterPos = cells[0][0].cellSize / 2;
    for (int row = 0; row < 8; row++) {
        int rowPos = row * cells[0][0].cellSize;
        for (int col = 0; col < 8; col++) {
            int colPos = col * cells[0][0].cellSize;
            Cell currentCell = cells[row][col];
            if (currentCell.cellType != emptyCell) {
                Color qorkiColor = getQorkiColor(currentCell);
                DrawCircle(cellCenterPos + colPos, cellCenterPos + rowPos, qorki.qorkiSize, qorkiColor);
            }
        }
    }
}

Color getQorkiColor(Cell cell) {
    switch (cell.cellType) {
    case player1Qorki:
        return BLACK;
    case player1KingQorki:
        return RED;
    case player2Qorki:
        return WHITE;
    case player2KingQorki:
        return DARKBLUE;
    default:
        return GRAY;
    }
}

void updateGame(Cell cells[8][8], Game& game)
{
    static Cell selectedCell;
    static Cell targetCell;

    int selectedXPos;
    int selectedYPos;

    // Check if cellLock is active (capturing mode)
    if (game.cellLock == 1)
    {
        selectedCell = game.capturingPiece;

        // Handle right mouse button click for target selection
        if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT))) {
            selectedXPos = GetMouseX();
            selectedYPos = GetMouseY();
            targetCell = getCell(selectedXPos, selectedYPos);

            // Handle moves for kings
            if (selectedCell.cellType == player1KingQorki || selectedCell.cellType == player2KingQorki) {
                // Check if targetCell matches any of the potential options for king
                if (targetCell.cellType == game.optionPiece1.cellType || targetCell.cellType == game.optionPiece2.cellType ||
                    targetCell.cellType == game.optionPiece3.cellType || targetCell.cellType == game.optionPiece4.cellType)
                {
                    // Execute the king move
                    handleKingQorkiMove(selectedCell, targetCell, cells, game);
                    game.cellLock = 0; // Reset lock after move
                }
            }
            // Handle moves for regular pieces (non-kings)
            else if (selectedCell.cellType == player1Qorki || selectedCell.cellType == player2Qorki) {
                if (targetCell.cellType == game.optionPiece1.cellType ||
                    targetCell.cellType == game.optionPiece2.cellType) {
                    handleQorkiMove(selectedCell, targetCell, cells, game);
                    game.cellLock = 0; // Reset lock after move
                }
            }
            else {
                turnchanger(game);
            }
        }
    }
    // Normal selection mode (no active capturing)
    else
    {
        // Handle left mouse button for piece selection
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            selectedXPos = GetMouseX();
            selectedYPos = GetMouseY();
            selectedCell = getCell(selectedXPos, selectedYPos);
        }

        // Handle right mouse button for target selection
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            selectedXPos = GetMouseX();
            selectedYPos = GetMouseY();
            targetCell = getCell(selectedXPos, selectedYPos);
        }
    }

    // Handle moves based on piece type
    if (cells[selectedCell.row][selectedCell.col].cellType == player1KingQorki ||
        cells[selectedCell.row][selectedCell.col].cellType == player2KingQorki) {
        handleKingQorkiMove(selectedCell, targetCell, cells, game);
    }
    else {
        handleQorkiMove(selectedCell, targetCell, cells, game);
    }

}

Cell getCell(int x, int y) {
    Cell c;
    c.row = y / c.cellSize;
    c.col = x / c.cellSize;
    return c;
}

void handleQorkiMove(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game) {
    int playerType;

    // Use if-else to set playerType based on current player
    if (game.currentPlayer == 0) {
        playerType = player1Qorki;
    }
    else {
        playerType = player2Qorki;
    }

    // Check if the selected cell has the correct Qorki
    if (cells[selectedCell.row][selectedCell.col].cellType == playerType) {

        if (isMoveValid(selectedCell, targetCell, cells, game)) {
            if (targetCell.row > (selectedCell.row + 1) || targetCell.row < (selectedCell.row - 1)) {
                capture(selectedCell, targetCell, cells, game);

            }
            else {
                moveQorki(selectedCell, targetCell, cells);
            }

            checkIsKing(targetCell, cells, game);
            turnchanger(game);
        }

    }
}

void moveQorki(Cell selectedCell, Cell targetCell, Cell cells[8][8]) {
    cells[targetCell.row][targetCell.col].cellType = cells[selectedCell.row][selectedCell.col].cellType;
    removeQorki(selectedCell, cells);
}

void removeQorki(Cell cell, Cell cells[8][8]) {
    cells[cell.row][cell.col].cellType = emptyCell;
}

void turnchanger(Game& game) {
    if (game.currentPlayer == 0) {
        game.currentPlayer = 1; // Switch to player 1
    }
    else {
        game.currentPlayer = 0; // Switch to player 0
    }
}

bool isMoveValid(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game) {
    // Check if the selected cell has a Qorki
    if (selectedCell.cellType == emptyCell)
        return false;

    // Check if the selected cell and the target cell are the same
    if (selectedCell.row == targetCell.row && selectedCell.col == targetCell.col)
        return false;
    // to keep it off the white cells
    if ((targetCell.row + targetCell.col) % 2 == 0)
        return false;

    // player specific rules =============================================================================================
    //player 1 moves
    if (game.currentPlayer == 0) {
        // player 1(TOP) to not go backward or more than 1 move
        if (targetCell.row <= selectedCell.row) {
            return false;
        }
        if (targetCell.row == selectedCell.row + 1 && abs(targetCell.col - selectedCell.col) == 1) {
            if ((targetCell.cellType != emptyCell) && (cells[targetCell.row][targetCell.col].cellType != emptyCell)) {
                return false;
            }
            return true;
        }
        if (targetCell.row > (selectedCell.row + 1)) {

            if (targetCell.row == selectedCell.row + 2 && abs(targetCell.col - selectedCell.col) == 2) {
                int middleRow = (selectedCell.row + targetCell.row) / 2;
                int middleCol = (selectedCell.col + targetCell.col) / 2;
                if (cells[targetCell.row][targetCell.col].cellType != emptyCell ||
                    targetCell.row >= 8 || targetCell.col < 0 || targetCell.col >= 8) {
                    return false;
                }
                else if (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki) {
                    return true;
                }
            }
            return false;
        }


    }
    //this is the second player
    if (game.currentPlayer == 1) {

        // player 2 (BOTTOM) to not go backward or more than 1 move
        if (targetCell.row >= selectedCell.row) {
            return false;
        }

        // Moving one cell diagonally
        if (targetCell.row == selectedCell.row - 1 && abs(targetCell.col - selectedCell.col) == 1) {
            if (cells[targetCell.row][targetCell.col].cellType != emptyCell) {
                return false;
            }
            return true;
        }
        //capturing and while moving two cells
        if (targetCell.row == selectedCell.row - 2 && abs(targetCell.col - selectedCell.col) == 2) {
            int middleRow = (selectedCell.row + targetCell.row) / 2;
            int middleCol = (selectedCell.col + targetCell.col) / 2;
            // Ensure target cell is empty and within bounds
            if (cells[targetCell.row][targetCell.col].cellType != emptyCell ||
                targetCell.row < 0 || targetCell.col < 0 || targetCell.col >= 8) {
                return false;
            }
            // Check if middle cell contains opponent's piece
            if (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki) {
                return true;
            }
        }
        return false;
    }
    return false;
}

void capture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game)
{
    // [ Remove the captured ]
    removeQorki(cells[(selectedCell.row + targetCell.row) / 2][(selectedCell.col + targetCell.col) / 2], cells);

    // [ Move selected ]
    cells[targetCell.row][targetCell.col].cellType = cells[selectedCell.row][selectedCell.col].cellType;

    // [ remove selected ]
    removeQorki(selectedCell, cells);

    // [ decrease's the other players pieces by 1 ]
    if (game.currentPlayer == 0)
        game.score.P2--;
    else
        game.score.P1--;

    // [ KING CAPTURE OR NORMAL CAPTURE ] [ TARGET CELL CAUSE WE MOVED THE SELECTED TO THE POSN OF THE TARGETED ]
    if (cells[targetCell.row][targetCell.col].cellType == player1KingQorki || cells[targetCell.row][targetCell.col].cellType == player2KingQorki)
    {

        // [ IS THERE ADDITIONAL ? ]
        if (checkAdditionalKingCapture(selectedCell, targetCell, cells, game)) {
            turnchanger(game);
            game.cellLock = 1;
            game.capturingPiece = targetCell;
        }
        else
        {
            game.cellLock = 0;
            game.optionsCount = 0;
        }

    }
    else
    {
        // If the piece is not a king, check for regular additional captures
        if (checkAdditionalCapture(selectedCell, targetCell, cells, game)) {
            turnchanger(game);
            game.cellLock = 1;  // Lock further moves to this piece
            game.capturingPiece = targetCell; // ONLY MOVING CELL
        }
        else {
            game.cellLock = 0;
        }
    }


}

bool checkAdditionalCapture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game) {

    // [ SET DIRECTION ]
    int direction = (game.currentPlayer == 0) ? 1 : -1;

    // [ CHECK RIGHT ]
    Cell potentialTargetCellRight = { targetCell.row + 2 * direction, targetCell.col + 2 };
    int middleRowRight = targetCell.row + direction;
    int middleColRight = targetCell.col + 1;
    // [ TARGET ROW INNOUND ] [ TARGET COLUMUN INBOUND ] [  ] 
    if (potentialTargetCellRight.row >= 0 && potentialTargetCellRight.row < 8 &&
        potentialTargetCellRight.col >= 0 && potentialTargetCellRight.col < 8 &&
        cells[potentialTargetCellRight.row][potentialTargetCellRight.col].cellType == emptyCell &&
        middleColRight >= 0 && middleColRight < 8) {

        if (game.currentPlayer == 0 && (cells[middleRowRight][middleColRight].cellType == player2Qorki || cells[middleRowRight][middleColRight].cellType == player2KingQorki))
        {
            game.cellLock = 1;
            game.capturingPiece = targetCell;
            return true; // Capture is possible
        }
        if (game.currentPlayer == 1 &&
            (cells[middleRowRight][middleColRight].cellType == player1Qorki ||
                cells[middleRowRight][middleColRight].cellType == player1KingQorki)) {
            return true; // Capture is possible
        }
    }

    // [ CHECK LEFT ]
    Cell potentialTargetCellLeft = { targetCell.row + 2 * direction, targetCell.col - 2 };

    int middleRowLeft = targetCell.row + direction;
    int middleColLeft = targetCell.col - 1;

    if (potentialTargetCellLeft.row >= 0 && potentialTargetCellLeft.row < 8 &&
        potentialTargetCellLeft.col >= 0 && potentialTargetCellLeft.col < 8 &&
        cells[potentialTargetCellLeft.row][potentialTargetCellLeft.col].cellType == emptyCell &&
        middleColLeft >= 0 && middleColLeft < 8) {

        if (game.currentPlayer == 0 &&
            (cells[middleRowLeft][middleColLeft].cellType == player2Qorki ||
                cells[middleRowLeft][middleColLeft].cellType == player2KingQorki)) {
            game.cellLock = 1;
            game.capturingPiece = targetCell;
            return true; // Capture is possible
        }
        if (game.currentPlayer == 1 &&
            (cells[middleRowLeft][middleColLeft].cellType == player1Qorki ||
                cells[middleRowLeft][middleColLeft].cellType == player1KingQorki)) {
            return true; // Capture is possible
        }
    }

    return false; // No additional capture found
}



//==============================================================================================================================================================
// [ KING STUFF ]
//==============================================================================================================================================================

void checkIsKing(Cell targetCell, Cell cells[8][8], Game& game) {


    // Check if player 1's piece has reached the other side (row 7)
    if (targetCell.row == 7 && game.currentPlayer == 0) {
        cells[targetCell.row][targetCell.col].cellType = player1KingQorki; // Promote to king of player1
    }
    // Check if player 2's piece has reached the other side (row 0)
    else if (targetCell.row == 0 && game.currentPlayer == 1) {
        cells[targetCell.row][targetCell.col].cellType = player2KingQorki; // Promote to king of player2
    }
}

void handleKingQorkiMove(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game)
{
    // [ WHOSE TURN ] 
    int playerType = (game.currentPlayer == 0) ? player1KingQorki : player2KingQorki;


    // [ CHECK SELECTED ]
    if (cells[selectedCell.row][selectedCell.col].cellType == playerType)
    {
        // [ VALID? ]
        if (isKingMoveValid(selectedCell, targetCell, cells, game))
        {
            // [ CAPTURE OR NOT ]
            if (abs(targetCell.row - selectedCell.row) > 1 || abs(targetCell.col - selectedCell.col) > 1)
            {
                capture(selectedCell, targetCell, cells, game);  // Handle capture logic
            }
            else
            {
                moveQorki(selectedCell, targetCell, cells);  // Handle normal move logic
            }
            turnchanger(game);
        }
    }
}

bool isKingMoveValid(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game) {
    // Check if the selected cell has a Qorki or King
    if (selectedCell.cellType == emptyCell)
        return false;

    // Ensure the target cell is not a white square (Qorkis can only move on dark squares)
    if ((targetCell.row + targetCell.col) % 2 == 0)
        return false;
    // Check if the selected cell and the target cell are the same
    if (selectedCell.row == targetCell.row && selectedCell.col == targetCell.col)
        return false;

    // King Qorki can move backward and forward (no player restrictions)
    // but current player should match with their specfic kings

    if ((game.currentPlayer == 0 && player1KingQorki) || game.currentPlayer == 1 && player2KingQorki) {

        if (abs(targetCell.row - selectedCell.row) == 1 && abs(targetCell.col - selectedCell.col) == 1) {
            if (cells[targetCell.row][targetCell.col].cellType == emptyCell) {
                return true; // Valid move
            }
            return false;
        }


        if (abs(targetCell.row - selectedCell.row) == 2 && abs(targetCell.col - selectedCell.col) == 2) {
            int middleRow = (selectedCell.row + targetCell.row) / 2;
            int middleCol = (selectedCell.col + targetCell.col) / 2;
            if (cells[targetCell.row][targetCell.col].cellType == emptyCell &&
                cells[middleRow][middleCol].cellType != emptyCell &&
                ((game.currentPlayer == 0 && (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki)) ||
                    (game.currentPlayer == 1 && (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki)))) {
                return true; // Valid capture
            }
            return false;
        }
        return false;

    }

    return false; // Invalid move
}

bool checkAdditionalKingCapture(Cell selectedCell, Cell targetCell, Cell cells[8][8], Game& game) {
    int captureCount = 0;  // To count the number of capture options available

    // [ 4-POSSIBLE CAPTURES ]
    Cell potentialTargetCellLeftDown = { targetCell.row + 2, targetCell.col - 2 }; // Down-left diagonal
    Cell potentialTargetCellRightDown = { targetCell.row + 2, targetCell.col + 2 }; // Down-right diagonal
    Cell potentialTargetCellLeftUp = { targetCell.row - 2, targetCell.col - 2 }; // Up-left diagonal
    Cell potentialTargetCellRightUp = { targetCell.row - 2, targetCell.col + 2 }; // Up-right diagonal

    // [ potential capture in the down-right ] 
    if (potentialTargetCellRightDown.row < 8 && potentialTargetCellRightDown.col < 8)
    {
        // [ target cell in down-right is empty ]
        if (cells[potentialTargetCellRightDown.row][potentialTargetCellRightDown.col].cellType == emptyCell)
        {
            int middleRow = targetCell.row + 1; // Row of the piece being captured
            int middleCol = targetCell.col + 1; // Column of the piece being captured

            // Check if the middle cell contains an opponent's piece
            if (middleCol < 8 && middleRow < 8 &&
                ((game.currentPlayer == 0 && (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki)) ||
                    (game.currentPlayer == 1 && (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki)))) {

                // Store potential capture location
                if (captureCount < 4) game.optionPiece1 = potentialTargetCellRightDown;
                captureCount++; // Increment capture count

            }
        }
    }

    // Check for a potential capture in the down-left diagonal direction
    if (potentialTargetCellLeftDown.row < 8 && potentialTargetCellLeftDown.col >= 0) {
        // Check if the target cell in down-left is empty
        if (cells[potentialTargetCellLeftDown.row][potentialTargetCellLeftDown.col].cellType == emptyCell) {
            int middleRow = targetCell.row + 1; // Row of the piece being captured
            int middleCol = targetCell.col - 1; // Column of the piece being captured
            // Check if the middle cell contains an opponent's piece
            if (middleCol >= 0 && middleRow < 8 &&
                ((game.currentPlayer == 0 && (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki)) ||
                    (game.currentPlayer == 1 && (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki)))) {
                // Store potential capture location
                if (captureCount < 4) game.optionPiece2 = potentialTargetCellLeftDown;
                captureCount++; // Increment capture count
            }
        }
    }

    // Check for a potential capture in the up-right diagonal direction
    if (potentialTargetCellRightUp.row >= 0 && potentialTargetCellRightUp.col < 8) {
        // Check if the target cell in up-right is empty
        if (cells[potentialTargetCellRightUp.row][potentialTargetCellRightUp.col].cellType == emptyCell) {
            int middleRow = targetCell.row - 1; // Row of the piece being captured
            int middleCol = targetCell.col + 1; // Column of the piece being captured
            // Check if the middle cell contains an opponent's piece
            if (middleCol < 8 && middleRow >= 0 &&
                ((game.currentPlayer == 0 && (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki)) ||
                    (game.currentPlayer == 1 && (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki)))) {
                // Store potential capture location
                if (captureCount < 4) game.optionPiece3 = potentialTargetCellRightUp;
                captureCount++; // Increment capture count
            }
        }
    }

    // Check for a potential capture in the up-left diagonal direction
    if (potentialTargetCellLeftUp.row >= 0 && potentialTargetCellLeftUp.col >= 0) {
        // Check if the target cell in up-left is empty
        if (cells[potentialTargetCellLeftUp.row][potentialTargetCellLeftUp.col].cellType == emptyCell) {
            int middleRow = targetCell.row - 1; // Row of the piece being captured
            int middleCol = targetCell.col - 1; // Column of the piece being captured
            // Check if the middle cell contains an opponent's piece
            if (middleCol >= 0 && middleRow >= 0 &&
                ((game.currentPlayer == 0 && (cells[middleRow][middleCol].cellType == player2Qorki || cells[middleRow][middleCol].cellType == player2KingQorki)) ||
                    (game.currentPlayer == 1 && (cells[middleRow][middleCol].cellType == player1Qorki || cells[middleRow][middleCol].cellType == player1KingQorki)))) {
                // Store potential capture location
                if (captureCount < 4) game.optionPiece4 = potentialTargetCellLeftUp;
                captureCount++; // Increment capture count
            }
        }
    }
    game.optionsCount = captureCount;// the amount per capture
    // Return true if any captures are available; otherwise, return false
    if (captureCount > 0) {
        return true;
    }
    return false;
}



//==============================================================================================================================================================
// [ SAVE STUFF ]
//==============================================================================================================================================================

void saveState(Game& game) {
    //assigned a name for the data to be kept
    std::string filename = "dama.txt";

    //open a stream to the file
    std::ofstream fout(filename, std::ios::binary | std::ios::out);
    // assigned a variable to memory


    if (fout.fail()) {
        std::cout << "error couldn't open the file";
    }
    // write the data found in game to a file through the previously assigned variable
    if (fout.is_open()) {

        fout.write(reinterpret_cast<char*>(&game), sizeof(game));
        std::cout << "Game saved successfully!!";
        fout.close();
    }
    else {
        std::cout << "Unable to open the file!";
    }
}

void loadGame(Game& game) {
    std::string filename = "dama.txt";

    std::ifstream fin(filename, std::ios::binary | std::ios::in);

    if (fin.fail())
        std::cout << "error couldn't open the file";

    // read's the data we previously wrote in data to game
    if (fin.is_open())
    {
        fin.read(reinterpret_cast<char*>(&game), sizeof(game));
        std::cout << "Game loaded successfully!!";
        fin.close();
    }
    else
    {
        std::cout << "Unable to load the game!!";
    }
}

void checkWin(Game& game) {

    if (game.score.P2 == 0) {
        InitWindow(game.board.boardWidth, game.board.boardHeight / 2, "Winner Winner Chicken Dinner!!");
        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(BLACK);
            DrawText(game.playerOneName.c_str(), 60, 60, 50, GREEN);
            DrawText("Time to try again, buddy.", 60, 60, 50, GREEN);
            EndDrawing();
        }
        CloseWindow();
    }
    if (game.score.P1 == 0) {
        InitWindow(game.board.boardWidth, game.board.boardHeight / 2, "Winner Winner Chicken Dinner!!");
        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(BLACK);
            DrawText(game.playerTwoName.c_str(), 60, 60, 50, GREEN);
            DrawText("Time to try again, buddy.", 60, 60, 50, GREEN);
            EndDrawing();
        }
        CloseWindow();
    }

}