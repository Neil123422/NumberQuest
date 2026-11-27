#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Settings and attempt count for one round. */
typedef struct
{
    int maximumNumber;
    int maximumAttempts;
    int attemptsUsed;
} Game;

int readInteger(int *number)
{
    int character;

    while (1)
    {
        if (scanf("%d", number) == 1)
        {
            while ((character = getchar()) != '\n' && character != EOF)
            {
                /* Ignore anything else typed on this line. */
            }
            return 1;
        }

        if (feof(stdin))
        {
            return 0;
        }

        while ((character = getchar()) != '\n' && character != EOF)
        {
            /* Clear the bad input before trying again. */
        }
        printf("Please enter a whole number.\n");
    }
}

int chooseDifficulty(void)
{
    int choice;

    printf("\nChoose a difficulty:\n");
    printf("1. Easy   (1 to 20, 6 attempts)\n");
    printf("2. Medium (1 to 50, 7 attempts)\n");
    printf("3. Hard   (1 to 100, 8 attempts)\n");

    while (1)
    {
        printf("Enter your choice: ");
        if (!readInteger(&choice))
        {
            return 0;
        }

        if (choice >= 1 && choice <= 3)
        {
            return choice;
        }

        printf("Choose 1, 2, or 3.\n");
    }
}

int calculateScore(Game game)
{
    /* A correct guess with attempts left earns a higher score. */
    return (game.maximumAttempts - game.attemptsUsed + 1) * 10;
}

void playGame(Game game)
{
    int secretNumber;
    int guess;
    int won = 0;

    /* Modulo gives 0 to maximumNumber - 1, so add 1 for the game range. */
    secretNumber = rand() % game.maximumNumber + 1;

    printf("\nI have chosen a number from 1 to %d.\n", game.maximumNumber);
    printf("You have %d attempts.\n", game.maximumAttempts);

    while (game.attemptsUsed < game.maximumAttempts)
    {
        printf("Attempts remaining: %d\n",
               game.maximumAttempts - game.attemptsUsed);

        printf("Your guess: ");
        if (!readInteger(&guess))
        {
            printf("\nInput ended. Returning to the menu.\n");
            return;
        }

        if (guess < 1 || guess > game.maximumNumber)
        {
            printf("Enter a number between 1 and %d. This does not use an attempt.\n",
                   game.maximumNumber);
            continue;
        }

        /* Only guesses inside the selected range count as attempts. */
        game.attemptsUsed++;

        if (guess == secretNumber)
        {
            won = 1;
            break;
        }
        else if (guess < secretNumber)
        {
            printf("Too low.\n");
        }
        else
        {
            printf("Too high.\n");
        }
    }

    if (won)
    {
        printf("\nCorrect! You guessed the number in %d attempt(s).\n",
               game.attemptsUsed);
        printf("Your score: %d\n", calculateScore(game));
    }
    else
    {
        printf("\nNo attempts left. The number was %d.\n", secretNumber);
        printf("Your score: 0\n");
    }
}

int main(void)
{
    Game game;
    int choice;
    int difficulty;
    int running = 1;

    /* Seed once so later rounds can use different random values. */
    srand((unsigned int)time(NULL));

    printf("=================================\n");
    printf("          NUMBER QUEST\n");
    printf("=================================\n");

    while (running)
    {
        printf("\nMain Menu\n");
        printf("1. Play Game\n");
        printf("2. Exit\n");

        printf("Enter your choice: ");
        if (!readInteger(&choice))
        {
            break;
        }

        switch (choice)
        {
            case 1:
                difficulty = chooseDifficulty();
                if (difficulty == 0)
                {
                    running = 0;
                }
                else
                {
                    switch (difficulty)
                    {
                        case 1:
                            game.maximumNumber = 20;
                            game.maximumAttempts = 6;
                            break;
                        case 2:
                            game.maximumNumber = 50;
                            game.maximumAttempts = 7;
                            break;
                        case 3:
                            game.maximumNumber = 100;
                            game.maximumAttempts = 8;
                            break;
                    }

                    game.attemptsUsed = 0;
                    playGame(game);
                }
                break;
            case 2:
                running = 0;
                break;
            default:
                printf("Choose 1 or 2.\n");
        }
    }

    printf("\nThanks for playing Number Quest!\n");
    return 0;
}
