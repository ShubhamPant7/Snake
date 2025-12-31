#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct
{
    int x;
    int y;
} coordinates;

typedef struct Node
{
    coordinates body;
    struct Node* next;
} Node;

//Snake head
Node* head = NULL;

//Coordinate Definitions
coordinates snake;
coordinates food;
coordinates tail;

//Integer definitions
int rows = 30;
int columns = 80;

int direction;
int gameOver = 0;

int score = 0;

//Function definitions
void foodgen();
void draw();
int movement();
void delay(int milliseconds);
void grow(coordinates tail);
coordinates updateBody();
void hitting();

// Base functions (AI Generated)
void gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);  // Moves cursor to row y, column x
}
void clearScreen() {
    printf("\033[2J");  // Clears entire screen
}

void hideCursor() {
    printf("\033[?25l");
}

void showCursor() {
    printf("\033[?25h");
}

void setColor(const char* color) {
    printf("%s", color);
}

// Color definitions (AI Generated)
#define GREEN   "\x1b[32m"
#define RED     "\x1b[31m"
#define YELLOW  "\x1b[33m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"


// Create the game loop
int main(void)
{
    clearScreen();
    hideCursor();
    srand(time(NULL));

    snake.y = rows / 2;
    snake.x = columns / 2;
    direction = 4;

    foodgen();

    while (gameOver == 0)
    {
        draw();
        movement();
        delay(100);
    }

    gotoxy(columns / 2 - 5, rows / 2);
    setColor(RED);
    printf(" GAME OVER ");
    setColor(RESET);
    gotoxy(columns / 2 - 9, rows / 2 + 1);
    printf(" Final Score: %d ", score);
    gotoxy(columns / 2 - 12, rows / 2 + 3);
    printf(" Press any key to exit ");
    _getch();

    showCursor();
    clearScreen();
    gotoxy(0, 0);
    return 0;
}

// Create the board, the snake and the first food

void draw()
{

    gotoxy(0, 0);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (i == snake.y && j == snake.x)
            {
                setColor(GREEN);
                printf("O");
                setColor(RESET);
            }
            else if (i == food.y && j == food.x)
            {
                setColor(RED);
                printf("x");
                setColor(RESET);
            }
            else
            {
                Node* temp = head;
                int printed = 0;

                while (temp != NULL)
                {
                    if (temp->body.y == i && temp->body.x == j)
                    {
                        setColor(GREEN);
                        printf("o");
                        setColor(RESET);
                        printed = 1;
                        break;
                    }
                    temp = temp->next;
                }

                if (!printed)
                {
                    if (i == 0 || i == rows - 1)
                    {
                        printf("-");
                    }
                    else if (j == 0 || j == columns - 1)
                    {
                        printf("|");
                    }
                    else
                    {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }

    printf("Score: %i\n", score);
}



// Create the snake logic for movement
int movement(void)
{
    if (kbhit())
    {
        switch (_getch())
        {
            case 'w': if (direction != 2) direction = 1; break;
            case 's': if (direction != 1) direction = 2; break;
            case 'a': if (direction != 4) direction = 3; break;
            case 'd': if (direction != 3) direction = 4; break;
        }

    }

    coordinates tail = updateBody();

    // Move snake in current direction
    switch (direction)
    {
        case 1: snake.y--; break;
        case 2: snake.y++; break;
        case 3: snake.x--; break;
        case 4: snake.x++; break;
    }

    // wall collision logic
    if (snake.x <= 0 || snake.x >= columns ||
        snake.y <= 0 || snake.y >= rows )
    {
        gameOver = 1;
    }

    if (snake.y == food.y && snake.x == food.x)
    {
        grow(tail);
        score++;
        foodgen();
    }
    hitting();
    return 0;
}


void delay(int milliseconds)
{
    clock_t start = clock();
    while ((clock() - start) * 1000 / CLOCKS_PER_SEC < milliseconds);
}

// Create the randomly spawning food
void foodgen(void)
{
    food.x = rand() % (columns - 2) + 1;
    food.y = rand() % (rows - 2) + 1;
}

void grow(coordinates tail)
{
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->body.x = tail.x;
    new_node->body.y = tail.y;
    new_node->next = NULL;

    if (head == NULL)
    {
        head = new_node;
    }
    else
    {
        Node* temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

coordinates updateBody()
{
    Node* temp = head;
    int prevX = snake.x;
    int prevY = snake.y;

    while (temp != NULL)
    {
        int currX = temp->body.x;
        int currY = temp->body.y;

        temp->body.x = prevX;
        temp->body.y = prevY;

        prevX = currX;
        prevY = currY;

        if (temp->next == NULL)
        {
            tail.x = temp->body.x;
            tail.y = temp->body.y;
        }

        temp = temp->next;
    }

    return tail;
}

void hitting(void)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->body.x == snake.x && temp->body.y == snake.y)
        {
            gameOver = 1;
            break;
        }
        temp = temp->next;
    }
}
