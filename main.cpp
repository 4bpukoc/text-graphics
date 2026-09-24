#include <iostream>
#include <string>
#include "TextGraphics.h"

int main()
{
    srand(time(0));  
    char input = -1;
    TextGraphics graphics;

    int W = graphics.width();
    int H = graphics.height();

    //playuh
    int playerX = W / 2;
    int playerY = H / 2;
    int playerHP = 5;
    int faceX = 0;    
    int faceY = -1;  

    //bulleh
    const int MAX_BULLETS = 30;
    int  bulletX[MAX_BULLETS];
    int  bulletY[MAX_BULLETS];
    int  bulletDX[MAX_BULLETS];
    int  bulletDY[MAX_BULLETS];
    bool bulletActive[MAX_BULLETS];
    for (int i = 0; i < MAX_BULLETS; i++) bulletActive[i] = false;

    //THEOPPS
    const int NUM_ENEMIES = 5;
    int  enemyX[NUM_ENEMIES];
    int  enemyY[NUM_ENEMIES];
    bool enemyAlive[NUM_ENEMIES];
    int  enemiesLeft = NUM_ENEMIES;
    for (int i = 0; i < NUM_ENEMIES; i++)
    {
        enemyX[i] = rand() % W;
        enemyY[i] = rand() % H;
        enemyAlive[i] = true;
    }

    float enemySpeed = 0.20;   // lower = slower the opps 
    float enemyMoveCounter = 0.0;

    bool win = false;
    bool lose = false;

    while (input != ESCAPE)  // frame loop
    {
        ///input///////////////////////////////////////////////
        input = graphics.readKey();

        ///update//////////////////////////////////////////////
        if (input == 'r')  // restart
        {
            win = false;
            lose = false;
            playerX = W / 2;
            playerY = H / 2;
            playerHP = 5;
            faceX = 0; faceY = -1;
            enemiesLeft = NUM_ENEMIES;
            for (int i = 0; i < NUM_ENEMIES; i++)
            {
                enemyX[i] = rand() % W;
                enemyY[i] = rand() % H;
                enemyAlive[i] = true;
            }
            for (int i = 0; i < MAX_BULLETS; i++) bulletActive[i] = false;
        }
        else if (!win && !lose)
        {
            // move + set aim direction
            if (input == 'w' && playerY > 0) { playerY--; faceX = 0;  faceY = -1; }
            else if (input == 's' && playerY < H - 1) { playerY++; faceX = 0;  faceY = 1; }
            else if (input == 'a' && playerX > 0) { playerX--; faceX = -1; faceY = 0; }
            else if (input == 'd' && playerX < W - 1) { playerX++; faceX = 1;  faceY = 0; }

            // shoooooooo
            if (input == ' ')
            {
                for (int i = 0; i < MAX_BULLETS; i++)
                {
                    if (!bulletActive[i])
                    {
                        bulletActive[i] = true;
                        bulletX[i] = playerX + faceX;
                        bulletY[i] = playerY + faceY;
                        bulletDX[i] = faceX;
                        bulletDY[i] = faceY;
                        break;  // fire just one
                    }
                }
            }

            // move bullets + check hits
            for (int i = 0; i < MAX_BULLETS; i++)
            {
                if (bulletActive[i])
                {
                    bulletX[i] += bulletDX[i];
                    bulletY[i] += bulletDY[i];

                    if (bulletX[i] < 0 || bulletX[i] >= W ||
                        bulletY[i] < 0 || bulletY[i] >= H)
                    {
                        bulletActive[i] = false;  // left the screen
                    }
                    else
                    {
                        for (int e = 0; e < NUM_ENEMIES; e++)
                        {
                            if (enemyAlive[e] &&
                                bulletX[i] == enemyX[e] && bulletY[i] == enemyY[e])
                            {
                                enemyAlive[e] = false;
                                enemiesLeft--;
                                bulletActive[i] = false;
                                break;
                            }
                        }
                    }
                }
            }

            // move enemies toward player (on a timer)
            enemyMoveCounter += enemySpeed;
            if (enemyMoveCounter >= 1.0)
            {
                enemyMoveCounter = 0.0;
                for (int e = 0; e < NUM_ENEMIES; e++)
                {
                    if (enemyAlive[e])
                    {
                        if (enemyX[e] > playerX)      enemyX[e]--;
                        else if (enemyX[e] < playerX) enemyX[e]++;
                        if (enemyY[e] > playerY)      enemyY[e]--;
                        else if (enemyY[e] < playerY) enemyY[e]++;
                    }
                }
            }

            // enemy reaches you: -1 HP, enemy dies on contact
            for (int e = 0; e < NUM_ENEMIES; e++)
            {
                if (enemyAlive[e] && enemyX[e] == playerX && enemyY[e] == playerY)
                {
                    playerHP--;
                    enemyAlive[e] = false;
                    enemiesLeft--;
                }
            }

            // end conditions
            if (playerHP <= 0)       lose = true;
            else if (enemiesLeft <= 0) win = true;
        }

        ///draw////////////////////////////////////////////////
        graphics.clearScreen();

        // HUD
        graphics.putStringAt(0, 0, "DOOM-lite : WASD move+aim, SPACE shoot, R restart, ESC quit", Color::Yellow);
        graphics.putStringAt(1, 0, "HP: " + std::to_string(playerHP) +
            "   Monsters left: " + std::to_string(enemiesLeft), Color::Cyan);

        // buleh
        for (int i = 0; i < MAX_BULLETS; i++)
            if (bulletActive[i])
                graphics.putCharAt(bulletY[i], bulletX[i], '*', Color::Yellow);

        // opps
        for (int e = 0; e < NUM_ENEMIES; e++)
            if (enemyAlive[e])
                graphics.putCharAt(enemyY[e], enemyX[e], 'M', Color::Red);

		// playuh
        graphics.putCharAt(playerY, playerX, '@', Color::Green);

        if (win)
        {
            graphics.putStringAt(3, W / 2 - 4, "YOU WIN!!", Color::Green);
            graphics.putStringAt(4, W / 2 - 8, "Press r to restart", Color::Green);
        }
        else if (lose)
        {
            graphics.putStringAt(3, W / 2 - 4, "YOU DIED", Color::Red);
            graphics.putStringAt(4, W / 2 - 8, "Press r to restart", Color::Green);
        }

        graphics.draw();

        graphics.sleepMs(20);
    }

    return 0;
}