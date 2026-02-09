#include "Maze.hpp"
#include<iostream>
#include<random>
#include<windows.h>
#include<thread>
#include<chrono>
using std::cout;
using std::stack;
using std::pair;

Maze::Maze(int height, int width) :height(height), width(width) {
	build_maze();
}

	void Maze::build_maze() {
		graph.resize(height);
		for (size_t row = 0; row < height; row++) {
			graph.at(row).resize(width);
			for (size_t column = 0; column < width; column++) {
				graph.at(row).at(column) = WALL;
			}
		}

		// Finds a random start location
		// random direction
		//check if movement is valid
		start_location = random_odd_coordinate();
		graph.at(start_location.first).at(start_location.second) = ' ';

		current_location = start_location;
		stack.push(current_location);
		build_path();
	}

	void Maze::build_path() {
		while (!stack.empty()) {
			int random_direction;
			bool valid_direction_choosen = false;
			bool Move_up = false;
			bool Move_left = false;
			bool Move_down = false;
			bool Move_right = false;
			is_there_a_valid_direction(Move_up, Move_left, Move_down, Move_right);

			//Make the while loop   the if bellow is issue if is a while - debug issue was in the trandfer last time
			while (Move_up || Move_left || Move_down || Move_right) {
				random_direction = get_random_direction();

				valid_direction_choosen = is_it_a_valid_direction(Move_up, Move_left, Move_down, Move_right, random_direction);
				while (!valid_direction_choosen) {
					random_direction = get_random_direction();
					valid_direction_choosen = is_it_a_valid_direction(Move_up, Move_left, Move_down, Move_right, random_direction);
				}
				
				dig_segment_path(random_direction);
				Move_up = Move_left = Move_down = Move_right = false;
				is_there_a_valid_direction(Move_up, Move_left, Move_down, Move_right);
				valid_direction_choosen = false;
				stack.push(current_location);
			}
			// if current_location has no where to go
			current_location = stack.top();
			stack.pop();
		}
	}

		void Maze::dig_segment_path(int direction) {
			switch (direction) {
			case 1:
				//up
				transfer.first = current_location.first - 2;
				transfer.second = current_location.second;
				graph.at(current_location.first - 1).at(current_location.second) = ' ';
				graph.at(current_location.first - 2).at(current_location.second) = ' ';
				current_location = transfer;
				break;
			case 3:
				//left    
				transfer.first = current_location.first;
				transfer.second = current_location.second -2;
				graph.at(current_location.first).at(current_location.second - 1) = ' ';
				graph.at(current_location.first).at(current_location.second - 2) = ' ';
				current_location = transfer;
				break;
			case 5:
				//down
				transfer.first = current_location.first +2;
				transfer.second = current_location.second;
				graph.at(current_location.first + 1).at(current_location.second) = ' ';
				graph.at(current_location.first + 2).at(current_location.second) = ' ';
				current_location = transfer;
				break;
			default:
				// right and is 7
				transfer.first = current_location.first;
				transfer.second = current_location.second +2;
				graph.at(current_location.first).at(current_location.second + 1) = ' ';
				graph.at(current_location.first).at(current_location.second + 2) = ' ';
				current_location = transfer;
				break;
			}
		}

	void Maze::draw() {
		for (size_t row = 0; row < height; row++) {
			cout << '\n';
			for (size_t column = 0; column < width; column++) {
				cout << graph.at(row).at(column);
			}
		}
	}
	//1 - up, 3 - left,  5 - down, 7 - right
	int Maze::get_random_direction() {
		return random_odd_number(1, 7);
	}

	int Maze::random_odd_number(int minimum, int maximum) {
		static std::random_device rd;
		static std::default_random_engine engine(rd());
		std::uniform_int_distribution<> random_integer(minimum, maximum);
		int number = random_integer(engine);
		//test if number is odd or even
		while (number % 2 == 0) {
			number = random_integer(engine);
		}
		return number;
	}

	pair<int, int> Maze::random_odd_coordinate() {
		int column = random_odd_number(minimum, width-1);
		int row = random_odd_number(minimum, height-1);
		pair<int, int> coordinate(row, column);
		return coordinate;
	}

	bool Maze::is_it_a_valid_direction(bool& const up, bool& const left, bool& const down, bool& const right, int const direction) {
		bool valid = false;
		switch (direction) {
		case 1:
			//up
			valid = up;
			break;
		case 3:
			//left
			valid = left;
			break;
		case 5:
			//down
			valid = down;
			break;
		default:
			// right and is 7
			valid = right;
			break;
		}
		return valid;
	}

	void Maze::play() {

		int key;

		int row = player_location.first + 1;
		int column = player_location.second;

		COORD newCoord = { column, row };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), newCoord);

		do {
			key = get_key();
			if (key == VK_LEFT && graph.at(player_location.first).at(player_location.second - 1) != WALL) {
				erase_trail(column, row);
				column--;
				//graph.at(play_location.first).at(player_location.second) = ' ';
				player_location.second--;
			}
			else if (key == VK_RIGHT && graph.at(player_location.first).at(player_location.second + 1) != WALL) {
				erase_trail(column, row);
				column++;
				player_location.second++;
			}
			else if (key == VK_UP && graph.at(player_location.first - 1).at(player_location.second) != WALL) {
				erase_trail(column, row);
				row--;
				player_location.first--;
			}
			else if (key == VK_DOWN && graph.at(player_location.first + 1).at(player_location.second) != WALL) {
				erase_trail(column, row);
				row++;
				player_location.first++;
			}
			
			COORD newCoord = { column, row };
			SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), newCoord);
			cout << player;
		} while (player_location != end_location);
	} 
	
	void Maze::erase_trail(int column, int row) {
		
		COORD newCoord = { column, row };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), newCoord);
		if (row == start_location.first +1 && column == start_location.second) {
			cout << start_char;
		}
		else {
			cout << ' ';
		}	
	}

	void Maze::congrats(){
		COORD newCoord = { 0, height +1 };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), newCoord);
		cout << "Congrats!!! You win!! That was amazing!\n";
	}

	void Maze::set_game() {
		end_location = random_odd_coordinate();
		while (end_location == start_location || graph.at(end_location.first).at(end_location.second) == WALL) {
			end_location = random_odd_coordinate();
		}
		graph.at(end_location.first).at(end_location.second) = end_char;
		player_location = start_location;
		graph.at(player_location.first).at(player_location.second) = start_char;

	}

	void Maze::is_there_a_valid_direction(bool& up, bool& left, bool& down, bool& right) {
		//test up   is there a wall 2 steps away and not on edge    greater than 2 - won't hit top edge and less than 2 of max of height
		if (current_location.first > 2
			&& graph.at(current_location.first - 2).at(current_location.second) == WALL) {
			up = true;
		}
		// test left   is there a wall 2 steps away and not on a edge    
		if (current_location.second > 2
			&& graph.at(current_location.first).at(current_location.second - 2) == WALL) {
			left = true;
		}
		//test down
		if (current_location.first < height - 3
			&& graph.at(current_location.first + 2).at(current_location.second) == WALL) {
			down = true;
		}
		//test right
		if (current_location.second < width - 3
			&& graph.at(current_location.first).at(current_location.second + 2) == WALL) {
			right = true;
		}
	}
	int Maze::get_key() {
		int result = 0;
		while (result == 0)
		{
			if (GetAsyncKeyState(VK_LEFT) & 1) {
				result = VK_LEFT;
			}
			else if (GetAsyncKeyState(VK_UP) & 1) {
				result = VK_UP;
			}
			else if (GetAsyncKeyState(VK_RIGHT) & 1) {
				result = VK_RIGHT;
			}
			else if (GetAsyncKeyState(VK_DOWN) & 1) {
				result = VK_DOWN;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(10));
		}
		return result;
	}