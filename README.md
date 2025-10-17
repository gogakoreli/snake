# Snake Game
## Thinking process
I started by first creating the algorithm to the best path to the apple, skipping the "just find a way that works to the food" stage.
I once implemented a BFS already in a maze solver so I had the background of it.

### Methods I've considered when solving the algortihm
<h4> Dividing to subtasks </h4>

* Each move costs the same, therefore BFS might suit here.

* We already have representation of the map `map_array`.

* While traversing the graph, i need to mark visited nodes, therefore visited is a 2D array to map visited places on `map_array`.

* I also need to be able to traverse back the path i walked. I started by implementing this with recursion but quickly resorted to `previous_cell` array (iteration) since recursion depth was too high.

* When i pop the food from the queue i can stop immidiatley, since it is guranteed to be the shortest path (`find_path_to_food`).

* Since i dont actually store the path directly, only which cell led to the food, i will have to rebuild the path by backtracking from the food to the head (`build_snake_route_to_food`).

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

later on when i wanted to check that the highlting works while moving the snake, i set a pauses for a few seconds at each stage using a counter inside the `while(true)` loop in main, allowing me to overserve and test the highlighted route.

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
