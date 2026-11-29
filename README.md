# Number Quest

Number Quest is a simple number guessing game written in C as a mini project for the Fundamentals of Computer Programming course. The program asks the player to select a difficulty level, generates a random number within the chosen range, and gives the player a limited number of attempts to guess it.

## Features

- Three difficulty levels: Easy, Medium, and Hard
- Random number generation for every round
- Feedback for guesses that are too high or too low
- Attempt count that does not include out-of-range guesses
- Score calculation based on remaining attempts
- Input checking for invalid menu choices and text entries

## Difficulty Levels

| Level | Number Range | Maximum Attempts |
| --- | --- | --- |
| Easy | 1 to 20 | 6 |
| Medium | 1 to 50 | 7 |
| Hard | 1 to 100 | 8 |

## How to Play

1. Run the program.
2. Select **Play Game** from the main menu.
3. Choose a difficulty level.
4. Enter a number within the displayed range.
5. Follow the "Too high" or "Too low" hints until the number is guessed or the attempts are used.

The score is calculated as:

`(Maximum attempts - Attempts used + 1) * 10`

Guessing outside the selected range is not counted as an attempt.

## Running the Program

The project can be run using the available `number_quest.exe` executable or by compiling the source code.

Using GCC:

```sh
gcc number_quest.c -o number_quest.exe
./number_quest.exe
```

## Project Files

- `number_quest.c` - C source code
- `number_quest.exe` - compiled executable
- `README.md` - project information
- `Number_Quest_Project_Documentation` - Documentation regarding the project details