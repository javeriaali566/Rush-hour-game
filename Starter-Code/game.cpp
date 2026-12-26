//NAME: FATIMA RIAZ
//ROLL NO: 260201028
// CS 07 A
//============================================================
       //JAVERIA ALI RAJA
       // ROLL NO. 260201022
       // CS 07-A
// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <fstream>   //can read and write data (to save)
#include <cstdlib>    // for functions such as rand, srand

using namespace std;

    // CONSTANTS: 
<<<<<<< Updated upstream
const int GRID= 20;  // 20 rows and 20 columns
const int CELL_PX= 36;      //size of a cell
const int BOARD_X = 20;     //horizontal position    
const int BOARD_Y = 55;     //vertical position
const int HUD_X=760;        // the dispaly board
=======
const int GRID= 24;  // 24 rows and 24 columns
const int CELL_PX= 42;     
const int windowWidth = 1000;
const int windowHeight = 1020;
const int CAR_LIMIT = 7;    // keeping it small to avoid traffic
const int PASSENGER_LIMIT = 5;   //no. of passengers
const int BLOCK_LIMIT = 10;       // max obstacles
const int ROUND_SECONDS= 180;      // 180 seconds for one round(3 minutes)
const int MIN_PASSENGERS = 5;  // minimum passengers standing on the board
const int TRAIL_LEN = 6;          // how many past cells a car remembers
>>>>>>> Stashed changes

// Board cell types
const int ROAD = 0;
const int BUILDING = 1;
const int TREE = 2;
const int BOX = 3;

// Taxi types
const int YELLOW_TAXI = 0;
const int RED_TAXI = 1;

const int MAX_CARS = 20;            
const int MAX_PASSENGERS = 5;      //
const int MAX_HIGHSCORES = 5;
const int GAME_TIME_MS = 180000;
const int WIN_SCORE = 100;

//=================================================================
// screens                    //they can be given any values but should be different from eachother
//=================================================================
const int SCR_MENU = 0;
const int SCR_BOARD = 1;
const int SCR_PICK_TAXI = 2;
const int SCR_NAME = 3;
const int SCR_PLAY = 4;
const int SCR_END = 5;

// Direction vectors: Up, Right, Down, Left
const int dRow[4] = { -1, 0, 1, 0 };
const int dCol[4] = { 0, 1, 0, -1 };

// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
        


int currentScreen = SCR_MENU;         //the present screen

<<<<<<< Updated upstream
bool board[GRID][GRID];         
=======


    // obstacles
int blockRow[BLOCK_LIMIT];           //row of obstacle(cone)
int blockCol[BLOCK_LIMIT];           //column of obstacle(cone)
int blockTotal = 0;                  //number of cones used
>>>>>>> Stashed changes

 
   // waiting passengers
int pasRow[PASSENGER_LIMIT];
int pasCol[PASSENGER_LIMIT];
int pasDestRow[MAX_PASSENGERS];
int pasDestCol[MAX_PASSENGERS];
bool pasActive[MAX_PASSENGERS];


   // traffic cars (one slot per car in each array)
int carRow[CAR_LIMIT];
int carCol[CAR_LIMIT];
int carFacing[CAR_LIMIT];   
int carColor[CAR_LIMIT];              
bool carActive[MAX_CARS];
int carOvertakeTimer[MAX_CARS];


//taxi informations
int taxiRow = 0;          //row of taxi
int taxiCol = 0;          //column of taxi
int taxiColor = 0;  
bool taxiCarrying = false;
int taxiDestRow = -1;
int taxiDestCol = -1;
int taxiHitCooldown = 0;     


// Leaderboard
string highNames[MAX_HIGHSCORES];
int highScores[MAX_HIGHSCORES];
int highCount = 0;


// Game stats
string playerName = "";
int selectedColorChoice = 0;   // 0 = Yellow, 1 = Red, 2 = Random
int score = 0;
int passengersDropped = 0;
int overtakesCount = 0;
int activeCarCount = 4;
int elapsedMs = 0;
bool scoreSaved = false;

int trafficMoveInterval = 6;
int trafficTickCounter = 0;
string statusMessage = "Welcome! Pick up passengers with SPACE.";
int statusTimer = 0;


// ============================================================================
//  FUNCTION PROTOTYPES
// ============================================================================
void loadHighScores();
void saveHighScores(string name, int newScore);
bool boardIsConnected();
void generateBoard();
bool isCarAt(int r, int c, int ignoreIndex);
bool isPassengerAt(int r, int c);
bool isCellFree(int r, int c);
int countPassengers();
void spawnPassenger(int index);
void spawnCar(int index);
void updateStatus(string msg);
void initNewGame();
void checkOvertake();
void movePlayer(int dr, int dc);
void handleSpace();
void moveTrafficCars();
int screenX(int col);
int screenY(int row);
void drawBoard();
void drawObstacles();
void drawPassengers();
void drawCars();
void drawTaxi();

// ============================================================================
//  HIGH SCORES (file handling)
// ============================================================================

void loadHighScores() {
    highCount = 0;
    for (int i = 0; i < MAX_HIGHSCORES; i++) {
        highNames[i] = "---";
        highScores[i] = 0;
    }

    ifstream inFile("highscores.txt");
    if (!inFile.is_open()) {
        return;
    }

    string n;
    int s;
    while (highCount < MAX_HIGHSCORES && (inFile >> n >> s)) {
        highNames[highCount] = n;
        highScores[highCount] = s;
        highCount++;
    }
    inFile.close();
}

void saveHighScores(string name, int newScore) {
    if (name == "") {
        name = "Driver";
    }
    for (int i = 0; i < (int)name.size(); i++) {
        if (name[i] == ' ') {
            name[i] = '_';
        }
    }

    // Temporary arrays with room for one extra entry
    string tempNames[MAX_HIGHSCORES + 1];
    int tempScores[MAX_HIGHSCORES + 1];
    int total = highCount;

    for (int i = 0; i < total; i++) {
        tempNames[i] = highNames[i];
        tempScores[i] = highScores[i];
    }
    tempNames[total] = name;
    tempScores[total] = newScore;
    total++;

    // Bubble sort (highest first)
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (tempScores[j] < tempScores[j + 1]) {
                int t = tempScores[j];
                tempScores[j] = tempScores[j + 1];
                tempScores[j + 1] = t;

                string tn = tempNames[j];
                tempNames[j] = tempNames[j + 1];
                tempNames[j + 1] = tn;
            }
        }
    }

    if (total > MAX_HIGHSCORES) {
        highCount = MAX_HIGHSCORES;
    } else {
        highCount = total;
    }
    for (int i = 0; i < highCount; i++) {
        highNames[i] = tempNames[i];
        highScores[i] = tempScores[i];
    }

    ofstream outFile("highscores.txt");
    if (outFile.is_open()) {
        for (int i = 0; i < highCount; i++) {
            outFile << highNames[i] << " " << highScores[i] << "\n";
        }
        outFile.close();
    }
}


// Checks that all 4 corners are roads and all road cells connect to (0,0)
bool boardIsConnected() {
    if (board[0][0] != ROAD || board[0][GRID - 1] != ROAD ||
        board[GRID - 1][0] != ROAD || board[GRID - 1][GRID - 1] != ROAD) {
        return false;
    }
}

bool visited[GRID][GRID];
    int qR[400];
    int qC[400];
    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            visited[r][c] = false;
        }
    }

    int front = 0;
    int rear = 0;
    qR[rear] = 0;
    qC[rear] = 0;
    rear++;
    visited[0][0] = true;

    while (front < rear) {
        int cr = qR[front];
        int cc = qC[front];
        front++;

        for (int d = 0; d < 4; d++) {
            int nr = cr + dRow[d];
            int nc = cc + dCol[d];
            if (nr >= 0 && nr < GRID && nc >= 0 && nc < GRID) {
                if (!visited[nr][nc] && board[nr][nc] == ROAD) {
                    visited[nr][nc] = true;
                    qR[rear] = nr;
                    qC[rear] = nc;
                    rear++;
                }
            }
        }
    }

    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            if (board[r][c] == ROAD && !visited[r][c]) {
                return false;
            }
        }
    }
    return true;

    void generateBoard() {
    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            board[r][c] = ROAD;
        }
    }

    // List of cells where a building may go (not corners / start area)
    int candR[400];
    int candC[400];
    int candCount = 0;
    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            if ((r == 0 && c == 0) || (r == 0 && c == 1) || (r == 1 && c == 0) ||
                (r == 0 && c == GRID - 1) ||
                (r == GRID - 1 && c == 0) ||
                (r == GRID - 1 && c == GRID - 1)) {
                continue;
            }
            candR[candCount] = r;
            candC[candCount] = c;
            candCount++;
        }
    }

    // Shuffle the list
    for (int i = candCount - 1; i > 0; i--) {
        int j = (int)GetRandInRange(0, i + 1);
        int tr = candR[i];
        candR[i] = candR[j];
        candR[j] = tr;
        int tc = candC[i];
        candC[i] = candC[j];
        candC[j] = tc;
    }

    // Place 140 buildings (35% of 400) if the board stays connected
    int placed = 0;
    for (int i = 0; i < candCount && placed < 140; i++) {
        board[candR[i]][candC[i]] = BUILDING;
        if (boardIsConnected()) {
            placed++;
        } else {
            board[candR[i]][candC[i]] = ROAD;
        }
    }

    // Place 14 obstacles (alternating tree and box)
    int obsPlaced = 0;
    int tries = 0;
    while (obsPlaced < 14 && tries < 300) {
        tries++;
        int r = (int)GetRandInRange(0, GRID);
        int c = (int)GetRandInRange(0, GRID);
        if (r + c <= 2 ||
            (r == 0 && c == GRID - 1) ||
            (r == GRID - 1 && c == 0) ||
            (r == GRID - 1 && c == GRID - 1)) {
            continue;
        }
        if (board[r][c] == ROAD) {
            if (obsPlaced % 2 == 0) {
                board[r][c] = TREE;
            } else {
                board[r][c] = BOX;
            }
            if (boardIsConnected()) {
                obsPlaced++;
            } else {
                board[r][c] = ROAD;
            }
        }
    }
}

// ============================================================================
//  HELPERS & SPAWNING
// ============================================================================

bool isCarAt(int r, int c, int ignoreIndex) {
    for (int i = 0; i < activeCarCount; i++) {
        if (i == ignoreIndex) continue;
        if (carActive[i] && carRow[i] == r && carCol[i] == c) {
            return true;
        }
    }
    return false;
}

bool isPassengerAt(int r, int c) {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (pasActive[i] && pasRow[i] == r && pasCol[i] == c) {
            return true;
        }
    }
    return false;
}


bool isCellFree(int r, int c) {
    if (r < 0 || r >= GRID || c < 0 || c >= GRID) return false;
    if (board[r][c] != ROAD) return false;
    if (taxiRow == r && taxiCol == c) return false;
    if (isCarAt(r, c, -1)) return false;
    if (isPassengerAt(r, c)) return false;
    return true;
}

int countPassengers() {
    int count = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (pasActive[i]) count++;
    }
    return count;
}


void spawnPassenger(int index) {
    int pr = 0;
    int pc = 0;
    for (int tries = 0; tries < 500; tries++) {
        pr = (int)GetRandInRange(0, GRID);
        pc = (int)GetRandInRange(0, GRID);
        if (isCellFree(pr, pc)) break;
    }

    int dr = 0;
    int dc = 0;
    for (int tries = 0; tries < 500; tries++) {
        dr = (int)GetRandInRange(0, GRID);
        dc = (int)GetRandInRange(0, GRID);
        if (board[dr][dc] == ROAD && !(dr == pr && dc == pc)) break;
    }

    pasRow[index] = pr;
    pasCol[index] = pc;
    pasDestRow[index] = dr;
    pasDestCol[index] = dc;
    pasActive[index] = true;
}


void spawnCar(int index) {
    // Traffic cars are never RED or YELLOW
    int allowedColors[6] = { BLUE, CYAN, PURPLE, DARK_ORANGE, MAGENTA, TEAL };

    int cr = 0;
    int cc = 0;
    for (int tries = 0; tries < 500; tries++) {
        cr = (int)GetRandInRange(0, GRID);
        cc = (int)GetRandInRange(0, GRID);
        if (cr + cc <= 2) continue;
        if (isCellFree(cr, cc)) break;
    }

    carRow[index] = cr;
    carCol[index] = cc;
    carFacing[index] = (int)GetRandInRange(0, 4);
    carColor[index] = allowedColors[index % 6];
    carActive[index] = true;
    carOvertakeTimer[index] = 0;
}

void updateStatus(string msg) {
    statusMessage = msg;
    statusTimer = 60;
}

void checkOvertake() {
    for (int i = 0; i < activeCarCount; i++) {
        if (!carActive[i] || carOvertakeTimer[i] > 0) continue;

        int dr = ABS(taxiRow - carRow[i]);
        int dc = ABS(taxiCol - carCol[i]);

        if ((dr == 1 && dc == 0) || (dr == 0 && dc == 1)) {
            score += 1;
            overtakesCount++;
            carOvertakeTimer[i] = 25;
            updateStatus("Overtake! +1 point");
        }
    }
}

void movePlayer(int dr, int dc) {
    int nr = taxiRow + dr;
    int nc = taxiCol + dc;

    if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID) {
        return;
    }
    if (board[nr][nc] == BUILDING) {
        return;
    }

    // Tree or box
    if (board[nr][nc] == TREE || board[nr][nc] == BOX) {
        if (taxiHitCooldown == 0) {
            int penalty = 4;
            if (taxiColor == RED_TAXI) penalty = 2;
            score -= penalty;
            taxiHitCooldown = 8;
            updateStatus("Hit obstacle! -" + Num2Str(penalty) + " pts");
        }
        return;
    }

    // Passenger
    if (isPassengerAt(nr, nc)) {
        if (taxiHitCooldown == 0) {
            score -= 5;
            taxiHitCooldown = 10;
            updateStatus("Hit passenger! -5 pts");
        }
        return;
    }

    // Another car
    if (isCarAt(nr, nc, -1)) {
        if (taxiHitCooldown == 0) {
            int penalty = 2;
            if (taxiColor == RED_TAXI) penalty = 3;
            score -= penalty;
            taxiHitCooldown = 10;
            updateStatus("Hit another car! -" + Num2Str(penalty) + " pts");
        }
        return;
    }

    taxiRow = nr;
    taxiCol = nc;
    checkOvertake();
}

void handleSpace() {
    if (!taxiCarrying) {
        // Pick up a passenger standing next to the taxi
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (!pasActive[i]) continue;
            int dist = ABS(taxiRow - pasRow[i]) + ABS(taxiCol - pasCol[i]);
            if (dist <= 1) {
                taxiCarrying = true;
                taxiDestRow = pasDestRow[i];
                taxiDestCol = pasDestCol[i];
                pasActive[i] = false;
                updateStatus("Picked up! Go to GREEN cell.");
                return;
            }
        }
        updateStatus("Move next to a passenger first!");
    } else {
        if (taxiRow == taxiDestRow && taxiCol == taxiDestCol) {
            taxiCarrying = false;
            taxiDestRow = -1;
            taxiDestCol = -1;
            score += 10;
            passengersDropped++;
            updateStatus("Passenger dropped! +10 pts");

            // Keep passengers waiting on the board
            int needed = 4 - countPassengers();
            for (int i = 0; i < MAX_PASSENGERS && needed > 0; i++) {
                if (!pasActive[i]) {
                    spawnPassenger(i);
                    needed--;
                }
            }

            // Every 2 drops: one more car and faster traffic
            if (passengersDropped % 2 == 0) {
                if (activeCarCount < MAX_CARS) {
                    spawnCar(activeCarCount);
                    activeCarCount++;
                }
                if (trafficMoveInterval > 2) {
                    trafficMoveInterval--;
                }
                updateStatus("Drop +10! Traffic increased!");
            }
        } else {
            updateStatus("Drop only at the GREEN destination!");
        }
    }
}

void moveTrafficCars() {
    for (int i = 0; i < activeCarCount; i++) {
        if (!carActive[i]) continue;

        int r = carRow[i];
        int c = carCol[i];
        int d = carFacing[i];

        // Directions to try: straight, right, left, back
        int tryList[4];
        tryList[0] = d;
        tryList[1] = (d + 1) % 4;
        tryList[2] = (d + 3) % 4;
        tryList[3] = (d + 2) % 4;

        // 20% chance to turn instead of going straight
        if (GetRandInRange(0, 10) < 2) {
            int tmp = tryList[0];
            tryList[0] = tryList[1];
            tryList[1] = tmp;
        }

        for (int k = 0; k < 4; k++) {
            int nr = r + dRow[tryList[k]];
            int nc = c + dCol[tryList[k]];

            if (nr < 0 || nr >= GRID || nc < 0 || nc >= GRID) continue;
            if (board[nr][nc] != ROAD) continue;
            if (isPassengerAt(nr, nc)) continue;
            if (isCarAt(nr, nc, i)) continue;

            // Car runs into the player's taxi
            if (taxiRow == nr && taxiCol == nc) {
                if (taxiHitCooldown == 0) {
                    int penalty = 2;
                    if (taxiColor == RED_TAXI) penalty = 3;
                    score -= penalty;
                    taxiHitCooldown = 10;
                    updateStatus("Traffic hit you! -" + Num2Str(penalty) + " pts");
                }
                continue;
            }

            carRow[i] = nr;
            carCol[i] = nc;
            carFacing[i] = tryList[k];
            break;
        }
    }
}


// ============================================================================
//  DRAWING
// ============================================================================

int screenX(int col) {
    return BOARD_X + col * CELL_PX;
}

int screenY(int row) {
    return BOARD_Y + (GRID - 1 - row) * CELL_PX;
}

void drawBoard() {
    DrawRectangle(BOARD_X - 4, BOARD_Y - 4,
                  GRID * CELL_PX + 8, GRID * CELL_PX + 8,
                  colors[DARK_SLATE_GRAY]);

    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            int sx = screenX(c);
            int sy = screenY(r);

            if (board[r][c] == BUILDING) {
                DrawSquare(sx, sy, CELL_PX, colors[BLACK]);
                DrawRectangle(sx + 6, sy + 6, CELL_PX - 12, CELL_PX - 12, colors[DIM_GRAY]);
                DrawSquare(sx + 10, sy + 10, CELL_PX - 20, colors[BLACK]);
            } else {
                DrawSquare(sx, sy, CELL_PX, colors[WHITE]);
                DrawLine(sx, sy, sx + CELL_PX, sy, 1, colors[LIGHT_GRAY]);
                DrawLine(sx, sy, sx, sy + CELL_PX, 1, colors[LIGHT_GRAY]);
            }
        }
    }

    // Green destination cell
    if (taxiCarrying && taxiDestRow >= 0) {
        int dx = screenX(taxiDestCol);
        int dy = screenY(taxiDestRow);
        DrawSquare(dx + 2, dy + 2, CELL_PX - 4, colors[GREEN]);
        DrawSquare(dx + 9, dy + 9, CELL_PX - 18, colors[LIME_GREEN]);
    }
}

void drawObstacles() {
    for (int r = 0; r < GRID; r++) {
        for (int c = 0; c < GRID; c++) {
            if (board[r][c] != TREE && board[r][c] != BOX) continue;

            int sx = screenX(c);
            int sy = screenY(r);

            if (board[r][c] == TREE) {
                DrawRectangle(sx + 15, sy + 4, 6, 12, colors[SADDLE_BROWN]);
                DrawCircle(sx + 18, sy + 22, 10, colors[FOREST_GREEN]);
            } else {
                DrawSquare(sx + 6, sy + 6, CELL_PX - 12, colors[PERU]);
                DrawLine(sx + 6, sy + 6, sx + CELL_PX - 6, sy + CELL_PX - 6, 2, colors[SADDLE_BROWN]);
                DrawLine(sx + 6, sy + CELL_PX - 6, sx + CELL_PX - 6, sy + 6, 2, colors[SADDLE_BROWN]);
            }
        }
    }
}

void drawPassengers() {
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (!pasActive[i]) continue;

        int cx = screenX(pasCol[i]) + CELL_PX / 2;
        int cy = screenY(pasRow[i]) + CELL_PX / 2;

        // Stick figure
        DrawCircle(cx, cy + 9, 4.5f, colors[BLACK]);
        DrawLine(cx, cy + 4, cx, cy - 6, 2, colors[BLACK]);
        DrawLine(cx - 7, cy + 1, cx + 7, cy + 1, 2, colors[BLACK]);
        DrawLine(cx, cy - 6, cx - 5, cy - 14, 2, colors[BLACK]);
        DrawLine(cx, cy - 6, cx + 5, cy - 14, 2, colors[BLACK]);
    }
}

void drawCars() {
    for (int i = 0; i < activeCarCount; i++) {
        if (!carActive[i]) continue;

        int sx = screenX(carCol[i]);
        int sy = screenY(carRow[i]);

        DrawRectangle(sx + 4, sy + 10, CELL_PX - 8, 14, colors[carColor[i]]);
        DrawRectangle(sx + 9, sy + 20, CELL_PX - 18, 6, colors[LIGHT_STEEL_BLUE]);
        DrawCircle(sx + 10, sy + 8, 4.0f, colors[BLACK]);
        DrawCircle(sx + CELL_PX - 10, sy + 8, 4.0f, colors[BLACK]);
    }
}

void drawTaxi() {
    int sx = screenX(taxiCol);
    int sy = screenY(taxiRow);

    int bodyColor = RED;
    if (taxiColor == YELLOW_TAXI) bodyColor = YELLOW;

    DrawRectangle(sx + 3, sy + 10, CELL_PX - 6, 15, colors[bodyColor]);
    DrawRectangle(sx + 12, sy + 25, 12, 5, colors[BLACK]);
    DrawRectangle(sx + 8, sy + 16, CELL_PX - 16, 7, colors[LIGHT_CYAN]);
    DrawCircle(sx + 10, sy + 8, 4.5f, colors[BLACK]);
    DrawCircle(sx + CELL_PX - 10, sy + 8, 4.5f, colors[BLACK]);
}


// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

<<<<<<< HEAD
    


=======
void GameDisplay() {
    glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (currentScreen == MAIN_MENU) {
        drawMainMenu();
    } else if (currentScreen == LEADERBOARD) {
        drawLeaderboard();
    } else if (currentScreen == SETUP) {
        drawSetup();
    } else if (currentScreen == HELP) {
        drawHelp();
    } else if (currentScreen == PLAYING) {
        drawBoard();
        drawObstacles();
        drawPassengers();
        drawCars();
        drawTaxi();
        drawHUD();
    } else if (currentScreen == GAMEOVER) {
        drawGameOver();
    }

    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y) {
    if (currentScreen == PLAYING) {
        if (key == GLUT_KEY_LEFT) {
            movePlayer(0, -1);
        } else if (key == GLUT_KEY_RIGHT) {
            movePlayer(0, 1);
        } else if (key == GLUT_KEY_UP) {
            movePlayer(-1, 0);
        } else if (key == GLUT_KEY_DOWN) {
            movePlayer(1, 0);
        }
    }
    glutPostRedisplay();
}
>>>>>>> origin/main
// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {
    glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (currentScreen == MAIN_MENU) {
        drawMainMenu();
    } else if (currentScreen == LEADERBOARD) {
        drawLeaderboard();
    } else if (currentScreen == SETUP) {
        drawSetup();
    } else if (currentScreen == HELP) {
        drawHelp();
    } else if (currentScreen == PLAYING) {
        drawBoard();
        drawObstacles();
        drawPassengers();
        drawCars();
        drawTaxi();
        drawHUD();
    } else if (currentScreen == GAMEOVER) {
        drawGameOver();
    }

    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y) {
    if (currentScreen == PLAYING) {
        if (key == GLUT_KEY_LEFT) {
            movePlayer(0, -1);
        } else if (key == GLUT_KEY_RIGHT) {
            movePlayer(0, 1);
        } else if (key == GLUT_KEY_UP) {
            movePlayer(-1, 0);
        } else if (key == GLUT_KEY_DOWN) {
            movePlayer(1, 0);
        }
    }
    glutPostRedisplay();
}

// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        carX -= 10;         // move car left
    }
    else if (key == GLUT_KEY_RIGHT) {
        carX += 10;         // move car right
    }
    else if (key == GLUT_KEY_UP) {
        carY += 10;         // move car up
    }
    else if (key == GLUT_KEY_DOWN) {
        carY -= 10;         // move car down
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move the demo car back and forth automatically
    moveDemoCar();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    initializeroadmap();
    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)
    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();


    return 0;
}
