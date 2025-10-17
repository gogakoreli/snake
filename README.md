# Snake Game
## Thinking process
I started by first creating the algorithm to the best path to the apple, skipping the "just find a way that works to the food" stage.
I once implemented a BFS already in a maze game so I had the background of it.

### Methods I've considered when solving the algortihm
Since i havn't really performed the stage to "just find a way that works"
I immediately implemented a BFS which I chose because it finds the shortest path in an unweighted graph, fitting exactly the snake map.

Developing the algorithm, i started by implementing the `previous_cell` array with recursion instead but quickly resorted to iteration since recursion depth was too high.

While finding the best path, the algorithm first ignored the snake body itself, which i had to fix so that the algorithm will skip current route
if it hits the snake body.

### How I checked myself at each part.
I added this `pause()`:
```cpp
...
if (is_game_end(snake))
{
    game_over();
    break;
}
snake_map.redraw();
pause();
...
```
paired together with `insert_best_path` which highlights the best path, which I called
in the Snake CT like this:
```cpp
SnakeMap::SnakeMap(Snake *snake)
{
    this->snake = snake;
    srand(time(NULL));
    clear_map(this->map_array);
    update_snake_food(true);
    insert_best_path(find_best_path());
}
```

this setup allowed me to quick highlight the best path each time i modified and tested the algorithm.

### If I had more time
- Make the algorithm better by saving the current best path, and if the next step 
of the snake traverses the best path, don't recalculate the path.
- Fix `result.direction = Error;` line. Its working, but assigning Error to Direction when i have Command enum too is a bit of a code smell.
- Encapuslate the whole BFS algorithm in a separate class SnakePathFinder and use it like snake_path_finder.find_best_path().
- Currently, the algorithm does not consider the fact that the snake body moves each frame, therefore there might be an even shorter path.

# Itay's notes
- upgraded to cpp 17
- press 'h' to toggle cheating mode dynamically
- snake map is made of chars; while green '-' char is a string,
I had to either convert the array to string, or insert a special char that while printing the map, it will print a green '-'.
I chose the latter, inserting a special char ('+').
