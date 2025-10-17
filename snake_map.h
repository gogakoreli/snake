#ifndef _snake_map_h
#define _snake_map_h

#include "snake.h"
#include "macros.h"

#define DIRECTIONS_AMOUNT 4
#define MINIMUM_POSSIBLE_ROW 0
#define MINIMUM_POSSIBLE_COL 0

class SnakeMap
{
public:
  SnakeMap(Snake* snake);

public:
  void redraw();
  void update_score();
  void update_snake_food(bool force_update);

public:
  pair<int, int> snake_food;

private:
  bool is_within_bounds(int row, int col);
  bool find_path_to_food(vector<vector<bool>>& visited_cells, vector<vector<pair<int, int>>>& previous_cell);
  vector<pair<int, int>> build_snake_route_to_food(const vector<vector<pair<int, int>>>& previous_cell) const;
  std::vector<std::pair<int, int>> find_best_path();
  std::string snake_map_cell_to_print(char snake_map_cell);
  void insert_best_path(const std::vector<std::pair<int, int>>& best_path);

private:
  Snake* snake;
  char map_array[MAP_HEIGHT][MAP_WIDTH];

  inline static constexpr std::array<int, DIRECTIONS_AMOUNT> DELTA_COL{ {-1, 0, 1, 0} };
  inline static constexpr std::array<int, DIRECTIONS_AMOUNT> DELTA_ROW{ {0, -1, 0, 1} };
  inline static constexpr std::array<Direction, DIRECTIONS_AMOUNT> ALL_DIRECTIONS = { West, North, East, South };

};

void clear_map(char map_array[MAP_HEIGHT][MAP_WIDTH]);
void update_snake_head(char map_array[MAP_HEIGHT][MAP_WIDTH], Snake* snake);

#endif