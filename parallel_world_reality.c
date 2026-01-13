#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_LEVELS 20

int px, py;          // Player position
int boxX, boxY;      // Box position in World A
int doorX, doorY;    // Door position in World B
int currentWorld;    // 0 = World A, 1 = World B
int gridSize;        // Current level grid size
int levelTime;       // Countdown timer

/* Dynamic grids for the current level */
char **worldA;
char **worldB;

/* Level configurations: box and door positions (relative to grid) */
int boxPos[TOTAL_LEVELS][2] = {
    {1,1},{2,2},{3,1},{1,3},{2,1},
    {3,3},{4,1},{1,4},{2,3},{3,2},
    {4,2},{0,3},{1,2},{2,4},{3,0},
    {4,3},{0,1},{1,0},{3,4},{4,4}
};

int doorPos[TOTAL_LEVELS][2] = {
    {4,4},{3,4},{4,3},{2,4},{4,2},
    {1,4},{4,1},{0,4},{3,0},{2,0},
    {4,0},{0,2},{1,3},{2,1},{3,2},
    {4,3},{0,0},{1,1},{2,2},{3,3}
};

/* Clear console */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Allocate grid dynamically */
char **allocateGrid(int size){
    char **grid = (char **)malloc(size * sizeof(char *));
    for(int i=0;i<size;i++)
        grid[i] = (char *)malloc(size * sizeof(char));
    return grid;
}

/* Free grid */
void freeGrid(char **grid, int size){
    for(int i=0;i<size;i++) free(grid[i]);
    free(grid);
}

/* Initialize current level */
void initLevel(int level){
    gridSize = 5 + level; // Increasing size per level
    worldA = allocateGrid(gridSize);
    worldB = allocateGrid(gridSize);
    currentWorld = 0;

    px = 0; py = 0; // Player starts at top-left
    boxX = boxPos[level][0];
    boxY = boxPos[level][1];
    doorX = doorPos[level][0];
    doorY = doorPos[level][1];
    if(boxX>=gridSize) boxX = gridSize-2;
    if(boxY>=gridSize) boxY = gridSize-2;
    if(doorX>=gridSize) doorX = gridSize-1;
    if(doorY>=gridSize) doorY = gridSize-1;

    levelTime = (level+1)*15; // Timer increases by 15s per level

    for(int i=0;i<gridSize;i++)
        for(int j=0;j<gridSize;j++){
            worldA[i][j]='.';
            worldB[i][j]='.';
        }

    worldA[py][px]='P';
    worldA[boxY][boxX]='B';
    worldB[doorY][doorX]='D';
}

/* Print instructions */
void printInstructions(int level){
    printf("\n=== LEVEL %d ===\n", level+1);
    printf("WORLD A: Reach the box (B).\n");
    printf("WORLD B: Find and reach the door (D).\n");
    printf("Controls:\nW=Up, S=Down, A=Left, D=Right\nX=Switch World after touching box, Q=Quit Level\n");
    printf("Timer: %d seconds\n", levelTime);
    printf("Press ENTER to start...\n");
    getchar(); getchar();
}

/* Draw grid with borders */
void drawWorld(){
    printf("Current World: %s | Grid Size: %dx%d | Time left: %d seconds\n",
           currentWorld==0?"World A":"World B", gridSize, gridSize, levelTime);
    printf("+");
    for(int i=0;i<gridSize;i++) printf("---+");
    printf("\n");

    for(int i=0;i<gridSize;i++){
        for(int j=0;j<gridSize;j++){
            char cell = currentWorld==0?worldA[i][j]:worldB[i][j];
            if(i==py && j==px) printf("| P ");
            else printf("| %c ", cell);
        }
        printf("|\n+");
        for(int j=0;j<gridSize;j++) printf("---+");
        printf("\n");
    }
}

/* Move player */
void movePlayer(char move){
    int nx=px, ny=py;
    if(move=='W'||move=='w') ny--;
    if(move=='S'||move=='s') ny++;
    if(move=='A'||move=='a') nx--;
    if(move=='D'||move=='d') nx++;

    if(nx<0 || nx>=gridSize || ny<0 || ny>=gridSize) return;

    if(currentWorld==0){
        worldA[py][px]='.';
        px=nx; py=ny;
        worldA[py][px]='P';
    } else {
        worldB[py][px]='.';
        px=nx; py=ny;
        worldB[py][px]='P';
    }
}

/* Check box and door */
int checkBox(){ return (currentWorld==0 && px==boxX && py==boxY); }
int checkDoor(){ return (currentWorld==1 && px==doorX && py==doorY); }

/* Play a level */
void playLevel(int level){
    char move;
    int boxTouched = 0;
    time_t start, now;
    initLevel(level);
    printInstructions(level);
    time(&start);

    while(1){
        clearScreen();
        time(&now);
        int elapsed = (int)difftime(now,start);
        int remaining = levelTime - elapsed;
        if(remaining<=0){
            printf("\n⏰ Time Out! You didn't reach the door in time.\n");
            break;
        }

        drawWorld();
        if(!boxTouched && checkBox()){
            boxTouched=1;
            printf("\n✅ Box reached! Press X to switch to World B.\n");
        }
        if(boxTouched && currentWorld==1 && checkDoor()){
            printf("\n🎉 Level %d Completed! Time taken: %d seconds\n", level+1, elapsed);
            break;
        }

        printf("Enter move: ");
        scanf(" %c",&move);

        if(move=='Q'||move=='q') break;

        if(move=='X'||move=='x'){
            if(boxTouched){
                currentWorld = !currentWorld;
                // Keep player position same in World B
            } else {
                printf("\n⚠ You must reach the box first!\n");
                getchar();
            }
            continue;
        }

        movePlayer(move);
    }

    freeGrid(worldA, gridSize);
    freeGrid(worldB, gridSize);
}

/* Main menu */
int main(){
    int level;
    while(1){
        clearScreen();
        printf("=== PARALLEL REALITY GAME ===\n");
        printf("Enter Level (1-20) | 0 = Exit: ");
        scanf("%d",&level);
        if(level==0) break;
        if(level<1 || level>20){
            printf("Invalid level! Press Enter to continue.\n");
            getchar(); getchar();
            continue;
        }
        playLevel(level-1);
        printf("\nPress Enter to return to menu...\n");
        getchar(); getchar();
    }
    printf("\nThanks for playing!\n");
    return 0;
}