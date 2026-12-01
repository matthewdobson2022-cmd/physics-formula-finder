#include <raylib.h>
#include <algorithm>
#include <cctype>
#include "formulas.h"
#include "physquants.h"
using namespace std;

int titlex = 20;
int titley = 15;

bool ps1vis = false;
bool ps2vis = false;

string physquant1 = "";
string physquant2 = "";
string textToPrint = "";

int amount = 0;
int cycle = 0;

int main() {
    InitWindow(1, 1, "N5 physics formula finder");

    int monitor = GetCurrentMonitor();

    int monitorWidth = GetMonitorWidth(monitor);
    int monitorHeight = GetMonitorHeight(monitor);

    int appWidth = monitorWidth / 2.4;
    int appHeight = monitorHeight / 2.4;

    SetWindowSize(appWidth, appHeight);

    SetWindowPosition(
        (monitorWidth - appWidth) / 2,
        (monitorHeight - appHeight) / 2
    );

    SetTargetFPS(60);

    int titleFontSize = monitorHeight / 28.8;
    int answerFontSize = monitorHeight / 28.8;
    int listFontSize = monitorHeight / 100;

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground(DARKGRAY);

        int longestWordLength = MeasureText("gravitational potential energy", titleFontSize);

        int listy = 15;                             
        int listx = titlex + longestWordLength + 25;

        DrawText("Physics formula finder", titlex, titley, titleFontSize, WHITE);
        int mainTitleTextWidth = MeasureText("Physics formula finder", titleFontSize);
        DrawLine(titlex, titley + titleFontSize + 2, titlex + mainTitleTextWidth + 2, titley + titleFontSize + 2, WHITE);

        int search1yloc = 15 + titleFontSize + titley;
        int rectsearch1 = search1yloc + titleFontSize + 3;

        for (const auto& item : physquants) {
            textToPrint = to_string(item.first) + ". " + item.second;
            if (listy > appHeight) {
                listx = listx + 75;
                listy = 15;
            }
            DrawText(textToPrint.c_str(), listx, listy, listFontSize, WHITE);
            listy = listy + listFontSize + 5;
        }

        DrawText("Physical quantity 1", titlex, search1yloc, titleFontSize, WHITE);
        Rectangle searchBar1 = {titlex, rectsearch1, longestWordLength + titlex, titleFontSize + 5};
        DrawRectangleRounded(searchBar1, 0.5f, titleFontSize, BLACK);

        int search2yloc = rectsearch1 + titleFontSize + 3 + 25;
        int rectsearch2 = search2yloc + titleFontSize + 3;

        DrawText("Physical quantity 2", titlex, search2yloc, titleFontSize, WHITE);
        Rectangle searchBar2 = {titlex, rectsearch2, longestWordLength + titlex, titleFontSize + 5};
        DrawRectangleRounded(searchBar2, 0.5f, titleFontSize, BLACK);

        DrawRectangleLines(titlex - 3, search1yloc - 3, longestWordLength + titlex + 3 + 3, ((rectsearch1 + titleFontSize + 3) - (search1yloc - 3)) + 4, WHITE);
        DrawRectangleLines(titlex - 3, search2yloc - 3, longestWordLength + titlex + 3 + 3, ((rectsearch2 + titleFontSize + 3) - (search2yloc - 3)) + 4, WHITE);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();

            if (CheckCollisionPointRec(mousePos, searchBar1)) {
                if (ps2vis == true) {
                    ps2vis = false;
                    ps1vis = true;
                } else {
                    ps1vis = true;
                }
                physquant1 = "";
            } else if (CheckCollisionPointRec(mousePos, searchBar2)) {
                if (ps1vis == true) {
                    ps1vis = false;
                    ps2vis = true;
                } else {
                    ps2vis = true;
                }
                physquant2 = "";
            }
        }

        if (IsKeyPressed(KEY_ENTER)) {
            if (ps1vis == true) {
                ps1vis = false;
            }
            if (ps2vis == true) {
                ps2vis = false;
            }
        }

        if (ps1vis == true) {
            int key = GetCharPressed();

            if (key > 0) {
                char text = (char)key;
                physquant1 += text;
            } else if (IsKeyPressed(KEY_BACKSPACE) && !physquant1.empty()) {
                physquant1.pop_back();
            }
            DrawText(physquant1.c_str(), titlex + 10, rectsearch1 + 3, titleFontSize, WHITE);
        }

        if (ps2vis == true) {
            int key2 = GetCharPressed();

            if (key2 > 0) {
                char text2 = (char)key2;
                physquant2 += text2;
            } else if (IsKeyPressed(KEY_BACKSPACE) && !physquant2.empty()) {
                physquant2.pop_back();
            }
            DrawText(physquant2.c_str(), titlex + 10, rectsearch2 + 3, titleFontSize, WHITE);
        }

        DrawText(physquant1.c_str(), titlex + 10, rectsearch1 + 3, titleFontSize, WHITE);
        DrawText(physquant2.c_str(), titlex + 10, rectsearch2 + 3, titleFontSize, WHITE);

        int answery = rectsearch2 + 70;

        string realPhysquant1 = physquant1;
        string realPhysquant2 = physquant2;

        if (!physquant1.empty() && all_of(physquant1.begin(), physquant1.end(), [](unsigned char c) { return isdigit(c); })) {
            int phys1num = stoi(physquant1); 
            if (phys1num >= 1 && phys1num <= 45) {
                realPhysquant1 = physquants[phys1num];
            }
        }
        
        if (!physquant2.empty() && all_of(physquant2.begin(), physquant2.end(), [](unsigned char c) { return isdigit(c); })) {
            int phys2num = stoi(physquant2);
            if (phys2num >= 1 && phys2num <= 45) {
                realPhysquant2 = physquants[phys2num];
            }
        }                                             

            for (auto formula : formulas)
            {
                bool found1 = false;
                bool found2 = false;

                for (auto item : formula.second)
                {
                    if (realPhysquant1 == item)
                    {
                        found1 = true;
                    }
                    if (realPhysquant2 == item)
                    {
                        found2 = true;
                    }
                }
                if (found1 == true && found2 == true) {
                    if (realPhysquant1 == "resistance" && realPhysquant2 == "resistance")
                    {
                        if (cycle != 1)
                        {
                            answerFontSize = answerFontSize * 4;
                            answerFontSize = answerFontSize / 7;
                            cycle = 1;
                        }
                        DrawText(formula.first.c_str(), titlex, answery, answerFontSize, WHITE);
                    }
                    else
                    {
                        cycle = 0;
                        answerFontSize = titleFontSize;
                        DrawText(formula.first.c_str(), titlex, answery, answerFontSize, WHITE);
                    }
                    answery = answery + answerFontSize + 10;
                }
            }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}