// Maze_Project.cpp - Ava Kirkland - COMP 3450
#include <iostream>
#include <vector>
#include "Maze.hpp"
using std::cout;
using std::cin;

int main()
{
    int width;
    int height;
    cout << "What should be the width of the Maze?\nOdd number please\n";
    cin >> width;
    

    cout << "\nWhat should be the height of the Maze?\nOdd number please\n";
    cin >> height;
   
    if (width % 2 == 0) {
        width++;
    }
    if (height % 2 == 0) {
        height++;
    }
    Maze maze(height, width);
    cout << "What should be the starting character?\n";
    cin >> maze.start_char;

    cout << "What should be the destination character?\n";
    cin >> maze.end_char;

    cout << "What character should be the Player?\n";
    cin >> maze.player;
    
    maze.set_game();
    system("cls");
    maze.draw();
    maze.play();
    maze.congrats();
}