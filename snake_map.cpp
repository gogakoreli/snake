#include "snake_map.h"
#include "input.h"
#include "macros.h"

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>
#include <stdlib.h>
#include <time.h>

using namespace std;

bool SnakeMap::is_within_bounds(int row, int col)
{
  return row >= MINIMUM_POSSIBLE_ROW && row < MAP_HEIGHT && col >= MINIMUM_POSSIBLE_COL && col < MAP_WIDTH;
}

// performs the BFS search. returns true if food found, modifies previous_cell.
bool SnakeMap::find_path_to_food(vector<vector<bool>>& visited_cells, vector<vector<pair<int,int>>>& previous_cell)
{
  pair<int,int> snake_head = this->snake->snake_head;

  queue<pair<int,int>> bfs_queue;
  bfs_queue.push(snake_head);
  visited_cells[snake_head.first][snake_head.second] = true;

  while (!bfs_queue.empty()) {
    pair<int,int> current = bfs_queue.front();
    bfs_queue.pop();

    if (current == this->snake_food) {
      return true;
    }

    int current_row = current.first;
    int current_col = current.second;

    for (size_t i = 0; i < this->ALL_DIRECTIONS.size(); i++) {
      Direction direction = this->ALL_DIRECTIONS[i];
      int next_row = current_row + DELTA_ROW[direction];
      int next_col = current_col + DELTA_COL[direction];

      if (!this->is_within_bounds(next_row, next_col)) continue;
      if (visited_cells[next_row][next_col]) continue;

      char next_cell = this->map_array[next_row][next_col];
      if (next_cell == SNAKE_CHAR) continue;

      visited_cells[next_row][next_col] = true;
      previous_cell[next_row][next_col] = make_pair(current_row, current_col);
      bfs_queue.push(make_pair(next_row, next_col));
    }
  }

  return false;
}

// builds the path from food back to head.
vector<pair<int,int>> SnakeMap::build_snake_route_to_food(const vector<vector<pair<int,int>>>& previous_cell) const {
  vector<pair<int,int>> path;
  pair<int,int> current = this->snake_food;
  pair<int, int> &snake_head = this->snake->snake_head;

  while (!(current.first == snake_head.first && current.second == snake_head.second)) {
    path.push_back(current);
    current = previous_cell[current.first][current.second];
  }

  path.push_back(snake_head);
  std::reverse(path.begin(), path.end());

  return path;
}

vector<pair<int,int>> SnakeMap::find_best_path()
{
  vector<vector<bool>> visited_cells(MAP_HEIGHT, vector<bool>(MAP_WIDTH, false));
  vector<vector<pair<int,int>>> previous_cell(MAP_HEIGHT, vector<pair<int,int>>(MAP_WIDTH, make_pair(-1, -1)));

  bool found_food = this->find_path_to_food(visited_cells, previous_cell);
  if (!found_food) {
    throw runtime_error("No food :(");
  }

  vector<pair<int,int>> path = this->build_snake_route_to_food(previous_cell);
  if (!path.empty())
  {
    // remove head and food from path as we want only next steps to perform :D
    path.erase(path.begin());
    path.pop_back();
  }

  return path;
}

SnakeMap::SnakeMap(Snake *snake)
{
    this->snake = snake;
    srand(time(NULL));
    clear_map(this->map_array);
    update_snake_food(true);
}


std::string SnakeMap::snake_map_cell_to_print(char snake_map_cell)
{
  if (snake_map_cell == BEST_PATH_CHAR)
  {
    return "\033[32m-\033[0m";
  }

  return std::string(1, snake_map_cell);
}

void SnakeMap::redraw(void)
{
    clear_map(this->map_array);

    for (int i = 0; i < MAP_END; i++)
    {
        cout << endl;
    }
    update_score();
    vector<pair<int, int>> snake_parts = snake->snake_parts;
    for (int i = 0; i < snake_parts.size(); i++)
    {
        pair<int, int> tmp = snake_parts[i];
        map_array[tmp.first][tmp.second] = SNAKE_CHAR;
    }
    update_snake_head(map_array, snake);
    update_snake_food(false);
    map_array[snake_food.first][snake_food.second] = SNAKE_FOOD_CHAR;

    if (this->snake->cheating_enabled)
    {
      insert_best_path(find_best_path());
    }

    for (int i = 0; i < MAP_HEIGHT; i++)
    {
        for (int j = 0; j < MAP_WIDTH; j++)
        {
            cout << this->snake_map_cell_to_print(map_array[i][j]) << " ";
        }
        cout << endl;
    }

}

void SnakeMap::update_snake_food(bool force_update)
{
    if (snake->food_eaten || force_update)
    {
        while (true)
        {
            int random_i = rand() % MAP_WIDTH;
            int random_j = rand() % MAP_HEIGHT;
            if (map_array[random_i][random_j] == MAP_CHAR)
            {
                snake_food = make_pair(random_i, random_j);
                snake->set_snake_food(snake_food);
                snake->food_eaten = false;
                break;
            }
        }
    }
}

void clear_map(char map_array[MAP_HEIGHT][MAP_WIDTH])
{
  for (int i = 0; i < MAP_HEIGHT; i++)
  {
    for (int j = 0; j < MAP_WIDTH; j++)
    {
      map_array[i][j] = MAP_CHAR;
    }
  }
}

void SnakeMap::insert_best_path(const std::vector<std::pair<int,int>>& best_path)
{
  for (const auto& coord : best_path)
  {
    int row = coord.first;
    int col = coord.second;

    this->map_array[row][col] = BEST_PATH_CHAR;
  }
}

void update_snake_head(char map_array[MAP_HEIGHT][MAP_WIDTH], Snake *snake)
{
    char snake_head_char = SNAKE_CHAR;
    enum Direction direction = snake->get_direction();
    switch (direction)
    {
    case West:
        snake_head_char = SNAKE_HEAD_WEST;
        break;
    case North:
        snake_head_char = SNAKE_HEAD_NORTH;
        break;
    case East:
        snake_head_char = SNAKE_HEAD_EAST;
        break;
    case South:
        snake_head_char = SNAKE_HEAD_SOUTH;
        break;
    }
    pair<int, int> snake_head = snake->snake_head;
    map_array[snake_head.first][snake_head.second] = snake_head_char;
}

void SnakeMap::update_score(void)
{
    cout << "Score:" << snake->length << endl;
}