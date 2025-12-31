
# Snake50

Snake50 is a simple terminal version of the classic Snake game, written in C, for the CS50x Final Project! It uses ASCII art and ANSI escape codes for the visual design of the game.

#### Video Demo:  https://youtu.be/mIQ9kM6m2EM

# Description:

## Gameplay / Core content :

The player uses W A S D as in most popular modern games to control the snake's four directions, with an extra 'X' key to end the game. The goal of the game (as in classic snake) is to eat the most amount of fruits (or 'x's), however the length of the snake (and hence the difficulty) increases as you do so. The game ends when the snake hits a wall or a part of its own body.

## Files:

There is only one file as a part of this project, and that is snake.c. It contains all of the logic and functions needed to run Snake50. Some of the major components are:

### Structs:

 - **coordinates** : Stores the x and y positions, which is used for the snake's head, body and for the randomly spawning food
 - **Node** : Is used to define a linked list representing the segments of the snake's body

### Global variables:

 - **head** : Pointer to the head of the snake's body
 - **snake** : Coordinates to the snake's head
 - **food** : Coordinates to the food
 - **rows, columns** : Used to determine the size of the game space
 - **direction**: Used to store the current direction of the snake
 - **gameOver** : Set to 0, changes to 1 to signify that the game has ended
 - **score** : Used to record the player's score, incremented upon eating the fruits

 ### Functions:

  - **main()** : Used to run the loop of the game
  - **draw()** : Used to render the snake, the food, the playing space in the terminal
  - **movement()** : Used to take user input to change the direction of the snake, also checks for collisions with the wall and grows the snake
  - **delay()** : Ensures that snake doesnt go too fast (Could be decreased as score increases to make the game more difficult)
  - **foodgen()** : Randomly spawns the food
  - **grow()** : Adds a new node to the end of the body of the snake after a fruit is eaten
  - **hitting** : Checks if the snakes head is hitting the snakes body
  - **updateBody()** : Updates the positions of all of the parts of the snakes body.
  - **gotoxy()**, **clearScreen()**, **hideCursor()**, **showCursor()**, **setColor()** are all assisting functions that help make the screen loook better and the experience feel better


## Design Choices:

 1. The use of the the <conio.h> header file, specifically the  use of kbhit() and _getch allowed me to detect user key presses in real time as inputs, making the gameplay feel responsive as compared to taking input repeatedly requiring the enter key to be clicked after every input.

 2. The use of a singly linked list to store the snakes body segments allowed me to dynamically allow memory allocation and enable the snake to grow as long as system memory allows, rather than having a fixed cap. I also decided to use a linked list to refresh my memory of some of the earlier weeks of the project, so it was a personal choice, rather than using arrays which would have been faster.

 3. I decided to use ANSI escape codes rather than an external library for the visuals of the snake game. This makes the game simple and lightweight. I employed some supporting functions like clearScreen() or gotoxy() to help control how the screen appears.

 4. I used some AI for the ANSI escape codes, and how the game over screen would display, including the colors of the snake, text and food.


## Other features

 - Initially, my program caused the screen to flicker excessively, as I was redrawing the screen every single time. Using the gotoxy() functions, however instead of clearing the screen and redrawing every time, I only redrew the required spaces, greatly reducing flickering.

 - I also originally allowed for the user to reverse the direction of the snake, however added a piece of code in the switch cases that disallowed direct opposite movements (clicking S after the last input was W)


# Final Thoughts

All in all, building Snake50 was a very fun experience for someone like me who enjoys both building and playing games, and allowed me to jog my memory on the initial (and toughest for me) weeks, as I built my first completely solo project in C.

Im happy how it turned out and would love to improve on it in the future, perhaps adding a database that tracks users and high scores, or a better UI that closer resembles the modern day snake game rather than just using ASCII art. 
