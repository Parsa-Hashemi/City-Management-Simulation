
// Parsa Hashemi
// 40424193

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct GameState
{
    char Firstname[100];
    char Buildings[10][10];
    char Buildings_Made[100];
    int Buildings_Made_Column[100];
    int Buildings_Made_Row[100];
    int Count_Of_Buildings;
    double CurrentMoney;
    int Day;
    int Nth_player;
    int Money_From_Demolition_In_A_Day;
    int Is_Saved;
    int Finished;
    double Final_score;
    int Millionaire;
    int First_Build;
    int Upgrader;
    int Complete_City;
    int Count_Of_Shops_Day;
    int Count_Of_Houses_Day;
    int Count_Of_Farms_Day;
    int Count_Of_Parks_Day;

    int Count_Of_Shops_Game_Build;
    int Count_Of_Houses_Game_Build;
    int Count_Of_Farms_Game_Build;
    int Count_Of_Parks_Game_Build;

    int Count_Of_Shops_Game_Upgrade;
    int Count_Of_Houses_Game_Upgrade;
    int Count_Of_Farms_Game_Upgrade;
    int Count_Of_Parks_Game_Upgrade;

    int Count_Of_Shops_Game_Demolish;
    int Count_Of_Houses_Game_Demolish;
    int Count_Of_Farms_Game_Demolish;
    int Count_Of_Parks_Game_Demolish;

    char Password[100];
};
typedef struct GameState GameState;

void Game_Engine(GameState *GM);
void First_Menu();
void Delete_Username();
double Money_make(GameState *GM, int i, int j);
void Clear_the_buffer();
int Value_of_building(char building);
int Money_need(char building);
GameState New_Game();
int If_First_Build(GameState *GM);
int If_Millionaire(GameState *GM);
int If_Upgrader(GameState *GM);
int If_Complete_City(GameState *GM);
int Commands(GameState *GM);
int Random_Events(GameState *GM);
int Next_Day(GameState *GM);
int Build(GameState *GM);
int Demolish(GameState *GM);
void Exit_Game_No_One();
void Exit_Game(GameState *GM);
int Upgrade(GameState *GM);
void Final_score_calculation(GameState *GM);
void Continue_Game();
void my_sort(GameState players_finished[], int count_finished);
void Save_Game(GameState *GM);

int main()
{
    First_Menu();
}
// Functions
void Game_Engine(GameState *GM)
{
    int status = Commands(GM);
    while (status != 3 && status != 0)
        status = Commands(GM);
}
void First_Menu()
{
    // Game Abstraction
    printf("  ===============================\n");
    printf("     CITY MANAGEMENT SIMULATOR\n");
    printf("  ===============================\n");
    printf("  1.New Game\n  2.Continue Game\n  3.Delete Username\n  4.Exit\n");
    printf("  ===============================\n");
    // Inputting the choice
    int choice;
    printf("  Select an option : ");
    scanf("%d", &choice);
    Clear_the_buffer();
    // Exit
    if (choice == 4)
        Exit_Game_No_One();
    // New Game
    else if (choice == 1)
    {
        GameState GM;
        GM = New_Game();
        if (GM.Finished != 3)
            Game_Engine(&GM);
    }
    // Continue Game
    else if (choice == 2)
    {
        Continue_Game();
    }
    // Delete Username
    else if (choice == 3)
    {
        Delete_Username();
    }
}
void Delete_Username()
{
    FILE *db;
    int count = 0;
    db = fopen("database", "rb");
    fclose(db);
    if (db == NULL)
    {
        printf("  There is no player in the game yet!\n\n");
        First_Menu();
    }
    else
    {
        db = fopen("database", "rb");
        fread(&count, sizeof(int), 1, db);
        fclose(db);
        if (count == 0)
        {
            printf("  There is no player in the game yet!\n\n");
            First_Menu();
        }
        else
        {
            db = fopen("database", "rb");
            fread(&count, sizeof(int), 1, db);
            GameState GM;
            printf("  -------------------------------\n");
            printf("  Enter your name: ");
            scanf("%s", GM.Firstname);
            Clear_the_buffer();
            printf("\n  Enter your password: ");
            scanf("%s", GM.Password);
            Clear_the_buffer();
            GameState GM1;
            int checking = 0;
            for (int i = 0; i < count; i++)
            {
                fread(&GM1, sizeof(GameState), 1, db);
                if (strcmp(GM1.Firstname, GM.Firstname) == 0)
                {
                    checking = 1;
                    break;
                }
            }
            fclose(db);

            if (checking && (strcmp(GM.Password, GM1.Password) != 0))
            {
                printf("\n  YOUR PASSWORD IS WRONG!\n\n");
                First_Menu();
            }
            else if (checking && (strcmp(GM.Password, GM1.Password) == 0))
            {

                int check_finished = 0, count_finished = 0;
                db = fopen("database", "rb");
                fread(&count, sizeof(int), 1, db);
                GameState players[count];
                for (int i = 0; i < count; i++)
                {
                    fread(&GM1, sizeof(GameState), 1, db);
                    if (GM1.Finished)
                        count_finished++;
                    if (strcmp(GM1.Firstname, GM.Firstname) == 0)
                    {
                        if (GM1.Finished == 1)
                            check_finished = 1;
                    }
                    players[i] = GM1;
                }
                fclose(db);
                count--;
                db = fopen("database", "wb");
                fwrite(&count, sizeof(int), 1, db);
                count++;

                for (int i = 0; i < count; i++)
                {
                    if (strcmp(players[i].Firstname, GM.Firstname) != 0)
                        fwrite(&(players[i]), sizeof(GameState), 1, db);
                }
                fclose(db);

                int index = 0;
                char name[100];
                while (GM.Firstname[index] != '\0')
                {
                    name[index] = GM.Firstname[index];
                    index++;
                }
                name[index] = '.';
                index++;
                name[index] = 't';
                index++;
                name[index] = 'x';
                index++;
                name[index] = 't';
                index++;
                name[index] = '\0';
                remove(name);

                GameState players_finished[count_finished];

                if (count_finished <= 10 && check_finished)
                {

                    FILE *lb;
                    int count = 0;
                    lb = fopen("leaderboard.txt", "r");
                    char ch;

                    for (int i = 0; i < count_finished; i++)
                    {
                        for (int j = 1; j <= 2; j++)
                        {
                            while ((ch = getc(lb)) != ':')
                            {
                            }

                            if (j == 2)
                            {
                                fscanf(lb, "%lf", &players_finished[count].Final_score);
                                count++;
                            }
                            if (j == 1)
                            {
                                fscanf(lb, "%s", players_finished[count].Firstname);
                            }
                        }
                    }
                    fclose(lb);

                    FILE *address = fopen("leaderboard.txt", "w");

                    for (int i = 0; i < count; i++)
                    {
                        if (strcmp(players_finished[i].Firstname, GM.Firstname) != 0)
                            fprintf(address, "Player: %s    Final score: %f\n", (players_finished[i]).Firstname, (players_finished[i]).Final_score);
                    }

                    fclose(address);
                }
                else if (check_finished)
                {
                    FILE *lb;
                    int count = 0;
                    lb = fopen("leaderboard.txt", "r");
                    int ch;

                    for (int i = 0; i < 10; i++)
                    {
                        for (int j = 1; j <= 2; j++)
                        {
                            while ((ch = getc(lb)) != ':')
                            {
                            }

                            if (j == 2)
                            {
                                fscanf(lb, "%lf", &players_finished[count].Final_score);
                                count++;
                            }
                            if (j == 1)
                            {
                                fscanf(lb, "%s", players_finished[count].Firstname);
                            }
                        }
                    }
                    fclose(lb);
                    FILE *address = fopen("leaderboard.txt", "w");

                    for (int i = 0; i < 10; i++)
                    {
                        if (strcmp(players_finished[i].Firstname, GM.Firstname) != 0)
                            fprintf(address, "Player: %s    Final score: %f\n", (players_finished[i]).Firstname, (players_finished[i]).Final_score);
                    }
                    fclose(address);
                }
                printf("  The player is deleted successfully!\n\n");
                First_Menu();
            }
            else
            {
                printf("  Deletion failed. Please check the name and try again.\n\n");
                First_Menu();
            }
        }
    }
}

double Money_make(GameState *GM, int i, int j)
{
    int same_neighbor = 0, total_neighbor = 0;
    if ((*GM).Buildings[i][j] == 'h')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'h' || (*GM).Buildings[i - 1][j] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'h' || (*GM).Buildings[i][j - 1] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'h' || (*GM).Buildings[i + 1][j] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'h' || (*GM).Buildings[i][j + 1] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 10;
    }
    if ((*GM).Buildings[i][j] == 'H')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'h' || (*GM).Buildings[i - 1][j] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'h' || (*GM).Buildings[i][j - 1] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'h' || (*GM).Buildings[i + 1][j] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'h' || (*GM).Buildings[i][j + 1] == 'H')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 25;
    }
    if ((*GM).Buildings[i][j] == 's')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 's' || (*GM).Buildings[i - 1][j] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 's' || (*GM).Buildings[i][j - 1] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 's' || (*GM).Buildings[i + 1][j] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 's' || (*GM).Buildings[i][j + 1] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 20;
    }
    if ((*GM).Buildings[i][j] == 'S')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 's' || (*GM).Buildings[i - 1][j] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 's' || (*GM).Buildings[i][j - 1] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 's' || (*GM).Buildings[i + 1][j] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 's' || (*GM).Buildings[i][j + 1] == 'S')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 50;
    }
    if ((*GM).Buildings[i][j] == 'p')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'p' || (*GM).Buildings[i - 1][j] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'p' || (*GM).Buildings[i][j - 1] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'p' || (*GM).Buildings[i + 1][j] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'p' || (*GM).Buildings[i][j + 1] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 5;
    }
    if ((*GM).Buildings[i][j] == 'P')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'p' || (*GM).Buildings[i - 1][j] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'p' || (*GM).Buildings[i][j - 1] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'p' || (*GM).Buildings[i + 1][j] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'p' || (*GM).Buildings[i][j + 1] == 'P')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 15;
    }
    if ((*GM).Buildings[i][j] == 'f')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'f' || (*GM).Buildings[i - 1][j] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'f' || (*GM).Buildings[i][j - 1] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'f' || (*GM).Buildings[i + 1][j] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'f' || (*GM).Buildings[i][j + 1] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 15;
    }
    if ((*GM).Buildings[i][j] == 'F')
    {
        if (i - 1 >= 0)
        {
            if ((*GM).Buildings[i - 1][j] == 'f' || (*GM).Buildings[i - 1][j] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (j - 1 >= 0)
        {
            if ((*GM).Buildings[i][j - 1] == 'f' || (*GM).Buildings[i][j - 1] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (i + 1 <= 10)
        {
            if ((*GM).Buildings[i + 1][j] == 'f' || (*GM).Buildings[i + 1][j] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        if (j + 1 <= 10)
        {
            if ((*GM).Buildings[i][j + 1] == 'f' || (*GM).Buildings[i][j + 1] == 'F')
                same_neighbor++;
            total_neighbor++;
        }
        return ((double)same_neighbor / (double)total_neighbor + 1) * 35;
    }
}
void Clear_the_buffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ch = getchar();
}
int Value_of_building(char building)
{
    if (building == 'h')
        return 50;
    else if (building == 'f')
        return 80;
    else if (building == 's')
        return 100;
    else if (building == 'p')
        return 40;
    else if (building == 'H')
        return 100;
    else if (building == 'F')
        return 150;
    else if (building == 'S')
        return 200;
    else if (building == 'P')
        return 80;
}
int Money_need(char building)
{
    if (building == 'h')
        return 50;
    else if (building == 'H')
        return 30;
    else if (building == 'f')
        return 80;
    else if (building == 'F')
        return 50;
    else if (building == 's')
        return 100;
    else if (building == 'S')
        return 60;
    else if (building == 'p')
        return 40;
    else if (building == 'P')
        return 20;
}
GameState New_Game()
{
    FILE *db;
    int count = 0;
    db = fopen("database", "rb");
    if (db == NULL)
    {
        db = fopen("database", "wb");
        fseek(db, 0, SEEK_SET);
        fwrite(&count, sizeof(int), 1, db);
    }
    else
        fread(&count, sizeof(int), 1, db);
    fclose(db);

    GameState GM;
    printf("  -------------------------------\n");
    printf("  Enter your name: ");
    scanf("%s", GM.Firstname);
    Clear_the_buffer();
    printf("  Enter your password: ");
    scanf("%s", GM.Password);
    Clear_the_buffer();

    GameState GM1;
    int checking = 0;
    db = fopen("database", "rb");
    fread(&count, sizeof(int), 1, db);
    for (int i = 0; i < count; i++)
    {
        fread(&GM1, sizeof(GameState), 1, db);
        if (strcmp(GM1.Firstname, GM.Firstname) == 0)
        {
            checking = 1;
            break;
        }
    }
    fclose(db);
    if (checking && GM1.Finished)
    {
        printf("  You have finished the game before!\n\n  Use another Username!\n");
        GM.Finished = 3;
        First_Menu();
        return GM;
    }
    else if (checking && !GM1.Finished)
    {
        printf("  You have played this game before!\n\n  Use another Username or Continue your last game!\n");
        GM.Finished = 3;
        First_Menu();
        return GM;
    }
    else
    {

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
                GM.Buildings[i][j] = '.';
        }
        GM.Finished = 0;
        GM.Final_score = 0;
        GM.CurrentMoney = 200;
        GM.Day = 1;
        GM.Money_From_Demolition_In_A_Day = 0;

        GM.Nth_player = count + 1;
        GM.Millionaire = 0;
        GM.First_Build = 0;
        GM.Upgrader = 0;
        GM.Complete_City = 0;
        GM.Is_Saved = 0;
        GM.Count_Of_Buildings = 0;
        GM.Count_Of_Farms_Day = 0;
        GM.Count_Of_Houses_Day = 0;
        GM.Count_Of_Shops_Day = 0;
        GM.Count_Of_Parks_Day = 0;

        GM.Count_Of_Shops_Game_Build = 0;
        GM.Count_Of_Houses_Game_Build = 0;
        GM.Count_Of_Farms_Game_Build = 0;
        GM.Count_Of_Parks_Game_Build = 0;

        GM.Count_Of_Shops_Game_Upgrade = 0;
        GM.Count_Of_Houses_Game_Upgrade = 0;
        GM.Count_Of_Farms_Game_Upgrade = 0;
        GM.Count_Of_Parks_Game_Upgrade = 0;

        GM.Count_Of_Shops_Game_Demolish = 0;
        GM.Count_Of_Houses_Game_Demolish = 0;
        GM.Count_Of_Farms_Game_Demolish = 0;
        GM.Count_Of_Parks_Game_Demolish = 0;
        printf("  ===============================\n  ");

        return GM;
    }
}
int If_First_Build(GameState *GM)
{
    int check = 0;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] != '.')
                check = 1;
        }
    }
    if (check)
    {
        (*GM).First_Build = 1;
        printf("\n  ########### FIRST BUILD ###########\n\n");
        printf("  FIRST BUILD ACHIEVEMENT UNLOCKED! \n\n");
        printf("  You constructed your first building!(+$25 bonus)\n\n");
        (*GM).CurrentMoney += 25;
        printf("  -------------------------------\n");
        char wait;
        printf("\n  Press Enter to continue...\n");
        while ((wait = getchar()) != 10)
        {
            Clear_the_buffer();
            printf("  Press Enter to continue...\n");
        }
        return 1;
    }
    return 0;
}
int If_Millionaire(GameState *GM)
{
    if ((*GM).CurrentMoney >= 1000)
    {
        (*GM).Millionaire = 1;
        printf("\n  ########### MILLIONAIRE ###########\n\n");
        printf("  CONGRATULATIONS! You are now a MILLIONAIRE! \n\n");
        printf("  Achievement unlocked: Millionaire (+$100 bonus)\n\n");
        (*GM).CurrentMoney += 100;
        printf("  -------------------------------\n");
        char wait;
        printf("\n  Press Enter to continue...\n");
        while ((wait = getchar()) != 10)
        {
            Clear_the_buffer();
            printf("  Press Enter to continue...\n");
        }
        return 1;
    }
    return 0;
}
int If_Upgrader(GameState *GM)
{
    int count = 0;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] == 'H' || (*GM).Buildings[i][j] == 'F' || (*GM).Buildings[i][j] == 'S' || (*GM).Buildings[i][j] == 'P')
                count++;
        }
    }
    if (count == 5)
    {
        (*GM).Upgrader = 1;
        printf("\n  ########### UPGRADER ###########\n\n");
        printf("  Achievement: FIVE UPGRADES\n\n");
        printf("  You've upgraded 5 buildings to level 2!(+$50 bonus)\n\n");
        printf("  -------------------------------\n");
        (*GM).CurrentMoney += 50;
        char wait;
        printf("\n  Press Enter to continue...\n");
        while ((wait = getchar()) != 10)
        {
            Clear_the_buffer();
            printf("  Press Enter to continue...\n");
        }
        return 1;
    }
    return 0;
}

int If_Complete_City(GameState *GM)
{
    int check_total = 0;
    for (int i = 0; i < 10; i++)
    {
        int check = 1;
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] == '.')
                check = 0;
        }
        if (check)
            check_total = 1;
    }
    for (int i = 0; i < 10; i++)
    {
        int check = 1;
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[j][i] == '.')
                check = 0;
        }
        if (check)
            check_total = 1;
    }
    if (check_total)
    {
        (*GM).Complete_City = 1;
        printf("\n  ########### CITY COMPLETION! ###########\n\n");
        printf("  Achievement: FULL LINE CITY\n");
        printf("  You've filled an entire row or column!(+$200 bonus)\n");
        printf("  -------------------------------\n");
        (*GM).CurrentMoney += 200;
        char wait;
        printf("\n  Press Enter to continue...\n");
        while ((wait = getchar()) != 10)
        {
            Clear_the_buffer();
            printf("  Press Enter to continue...\n");
        }
        return 1;
    }
    return 0;
}
int Commands(GameState *GM)
{
    printf("\n  ########### COMMANDS ###########\n");
    printf("  Day: %d          Money: $%f \n", (*GM).Day, (*GM).CurrentMoney);
    printf("  -------------------------------\n    ");
    for (int i = 0; i < 10; i++)
        printf("%d ", i);
    printf("\n");
    for (int k = 0; k < 10; k++)
    {
        printf("  %d ", k);
        for (int j = 0; j < 10; j++)
            printf("%c ", (*GM).Buildings[k][j]);
        printf("\n");
    }
    if (!(*GM).Upgrader && If_Upgrader(GM))
        return 1;
    if (!(*GM).Millionaire && If_Millionaire(GM))
        return 1;
    if (!(*GM).First_Build && If_First_Build(GM))
        return 1;
    if (!(*GM).Complete_City && If_Complete_City(GM))
        return 1;
    char command;
    printf("\n  Commands:\n  (b)uild  (u)pgrade  (d)emolish  (n)ext_day  (s)ave  (e)xit\n\n  > Enter command:");
    scanf("%c", &command);
    Clear_the_buffer();
    printf("\n");

    if (command == 'b')
    {
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
        {
            status = Commands(GM);
            return status;
        }
    }
    else if (command == 'u')
    {
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
        {
            status = Commands(GM);
            return status;
        }
    }
    else if (command == 'd')
    {
        int status = Demolish(GM);
        if (status == 1)
            return 1;
        else
        {
            status = Commands(GM);
            return status;
        }
    }
    else if (command == 'n')
    {
        int status = Next_Day(GM);
        return status;
    }
    else if (command == 's')
    {
        Save_Game(GM);
        return 1;
    }
    else if (command == 'e')
    {
        Exit_Game(GM);
        return 0;
    }
    else
    {
        printf("  You have entered an invalid character. Please try again!");
        int status;
        status = Commands(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
}
int Random_Events(GameState *GM)
{
    srand(time(NULL));
    int chance_total_events = rand() % 100;
    if (chance_total_events < 20)
    {
        int chance_events = rand() % 6;
        if (chance_events == 0)
        {
            if ((*GM).Count_Of_Farms_Day != 0)
            {
                printf("\n  Random event happened!\n\n");
                printf("  ########### RAIN ###########\n\n");
                printf("\n\n  WEATHER ALERT: Gentle rain showers the city!\n");
                printf("\n\n  All farms are thriving with +10%% extra income today.\n\n");
                printf("  -------------------------------\n\n");
                char wait;
                printf("\n  Press Enter to continue...\n");
                while ((wait = getchar()) != 10)
                {
                    Clear_the_buffer();
                    printf("  Press Enter to continue...\n");
                }
            }
            return 0;
        }
        if (chance_events == 1)
        {
            if ((*GM).Count_Of_Shops_Day != 0)
            {
                printf("\n  Random event happened!\n\n");
                printf("  ########### CITY FESTIVAL ###########\n\n");
                printf("\n\n  CITY FESTIVAL: The annual celebration has begun!\n");
                printf("\n\n  All shops are bustling with +15%% extra customers today.\n\n");
                printf("  -------------------------------\n\n");
                char wait;
                printf("\n  Press Enter to continue...\n");
                while ((wait = getchar()) != 10)
                {
                    Clear_the_buffer();
                    printf("  Press Enter to continue...\n");
                }
            }
            return 1;
        }
        if (chance_events == 2)
        {
            if ((*GM).Count_Of_Buildings != 0)
            {
                printf("\n  Random event happened!\n\n");
                printf("  ########### EARTHUAKE ###########\n\n");
                printf("  DISASTER STRIKES: A minor earthquake shakes the city!\n");
                printf("  One random building has been destroyed by the tremors.\n");
            }
            return 2;
        }
        if (chance_events == 3)
        {
            printf("\n  Random event happened!\n\n");
            printf("  ########### TREASURE FOUND ###########\n\n");
            printf("  LUCKY DAY: Construction workers uncover hidden treasure!\n");
            printf("  You receive a +100$ bonus to today's income!\n\n");
            printf("  -------------------------------\n\n");
            char wait;
            printf("\n  Press Enter to continue...\n");
            while ((wait = getchar()) != 10)
            {
                Clear_the_buffer();
                printf("  Press Enter to continue...\n");
            }
            return 3;
        }
        if (chance_events == 4)
        {
            printf("\n  Random event happened!\n\n");
            printf("  ########### TAX COLLECTION ###########\n\n");
            printf("  TAX AUDIT: City officials collect overdue taxes!\n");
            printf("  10%% of your current money has been deducted.\n\n");
            printf("  -------------------------------\n\n");
            char wait;
            printf("\n  Press Enter to continue...\n");
            while ((wait = getchar()) != 10)
            {
                Clear_the_buffer();
                printf("  Press Enter to continue...\n");
            }
            return 4;
        }
        if (chance_events == 5)
        {
            if ((*GM).Count_Of_Houses_Day != 0)
            {
                printf("\n  Random event happened!\n\n");
                printf("  ########### POOULATION BOOM ###########\n\n");
                printf("  POPULATION BOOM: New residents flock to the city!\n");
                printf("  All houses are fully occupied with +10%% extra rent income.\n\n");
                printf("  -------------------------------\n\n");
                char wait;
                printf("\n  Press Enter to continue...\n");

                while ((wait = getchar()) != 10)
                {
                    Clear_the_buffer();
                    printf("  Press Enter to continue...\n");
                }
            }
            return 5;
        }
    }
    return -1;
}
int Next_Day(GameState *GM)
{
    printf("  ########### NEXT DAY ###########\n\n");
    double house = 0, shop = 0, park = 0, farm = 0;
    int status_chance = Random_Events(GM);

    if (status_chance == 0)
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if ((*GM).Buildings[i][j] == 'h')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'H')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 's')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'S')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'p')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'P')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'f')
                    farm += Money_make(GM, i, j) + 10;
                if ((*GM).Buildings[i][j] == 'F')
                    farm += Money_make(GM, i, j) + 10;
            }
        }
    }
    else if (status_chance == 1)
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if ((*GM).Buildings[i][j] == 'h')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'H')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 's')
                    shop += Money_make(GM, i, j) + 15;
                if ((*GM).Buildings[i][j] == 'S')
                    shop += Money_make(GM, i, j) + 15;
                if ((*GM).Buildings[i][j] == 'p')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'P')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'f')
                    farm += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'F')
                    farm += Money_make(GM, i, j);
            }
        }
    }
    else if (status_chance == 2 || status_chance == 3 || status_chance == 4)
    {
        if (status_chance == 2 && (*GM).Count_Of_Buildings != 0)
        {
            srand(time(NULL));
            int demolished_building = rand() % (*GM).Count_Of_Buildings;
            int buildings_made_column[100];
            int buildings_made_row[100];
            char buildings_made[100];
            int cnt = 0;
            int row = (*GM).Buildings_Made_Row[demolished_building];
            int column = (*GM).Buildings_Made_Column[demolished_building];
            (*GM).Buildings[row][column] = '.';
            while ((*GM).Buildings_Made_Row[cnt] != row || (*GM).Buildings_Made_Column[cnt] != column)
            {
                buildings_made_column[cnt] = (*GM).Buildings_Made_Column[cnt];
                buildings_made_row[cnt] = (*GM).Buildings_Made_Row[cnt];
                buildings_made[cnt] = (*GM).Buildings_Made[cnt];
                cnt++;
            }

            while (cnt + 1 < (*GM).Count_Of_Buildings)
            {
                buildings_made_column[cnt] = (*GM).Buildings_Made_Column[cnt + 1];
                buildings_made_row[cnt] = (*GM).Buildings_Made_Row[cnt + 1];
                buildings_made[cnt] = (*GM).Buildings_Made[cnt + 1];
                cnt++;
            }
            (*GM).Count_Of_Buildings--;
            for (int i = 0; i < (*GM).Count_Of_Buildings; i++)
            {
                (*GM).Buildings_Made_Column[i] = buildings_made_column[i];
                (*GM).Buildings_Made_Row[i] = buildings_made_row[i];
            }
            printf("  The building in the %d row and %d column is demonished.\n\n", row, column);

            printf("  -------------------------------\n\n");
            char wait;
            printf("\n  Press Enter to continue...\n");

            while ((wait = getchar()) != 10)
            {
                Clear_the_buffer();
                printf("  Press Enter to continue...\n");
            }
        }
        else if (status_chance == 3)
            (*GM).CurrentMoney += 100;
        else if (status_chance == 4)
            (*GM).CurrentMoney = ((*GM).CurrentMoney / 10.0) * 9.0;
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if ((*GM).Buildings[i][j] == 'h')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'H')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 's')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'S')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'p')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'P')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'f')
                    farm += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'F')
                    farm += Money_make(GM, i, j);
            }
        }
    }
    else if (status_chance == 5)
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if ((*GM).Buildings[i][j] == 'h')
                    house += Money_make(GM, i, j) + 10;
                if ((*GM).Buildings[i][j] == 'H')
                    house += Money_make(GM, i, j) + 10;
                if ((*GM).Buildings[i][j] == 's')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'S')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'p')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'P')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'f')
                    farm += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'F')
                    farm += Money_make(GM, i, j);
            }
        }
    }
    else
    {
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                if ((*GM).Buildings[i][j] == 'h')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'H')
                    house += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 's')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'S')
                    shop += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'p')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'P')
                    park += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'f')
                    farm += Money_make(GM, i, j);
                if ((*GM).Buildings[i][j] == 'F')
                    farm += Money_make(GM, i, j);
            }
        }
    }
    printf("  --- Day %d Ended ---\n", (*GM).Day);
    printf("  Income Report:\n");
    int check = 0;
    if (house != 0)
    {
        printf("  - Houses:  $%f\n", house);
        check = 1;
    }
    if (farm != 0)
    {
        printf("  - Farms:  $%f\n", farm);
        check = 1;
    }
    if (shop != 0)
    {
        printf("  - Shops:  $%f\n", shop);
        check = 1;
    }
    if (park != 0)
    {
        printf("  - Parks:  $%f\n", park);
        check = 1;
    }
    if ((*GM).Money_From_Demolition_In_A_Day != 0)
    {
        printf("  - Demolition Refunds:  $%d\n", (*GM).Money_From_Demolition_In_A_Day);
        check = 1;
    }
    if (check == 0)
        printf("  A quiet day in the city. No income reported.\n");
    (*GM).Money_From_Demolition_In_A_Day = 0;
    printf("  -------------------\n");
    printf("  Total Income: $%f\n", park + shop + farm + house + (*GM).Money_From_Demolition_In_A_Day);
    (*GM).CurrentMoney += park + shop + farm + house;
    printf("  Current Money: $%f\n", (*GM).CurrentMoney);
    (*GM).Day++;
    (*GM).Is_Saved = 0;
    if ((*GM).Day != 11)
        printf("  Date changed to Day %d.\n\n", (*GM).Day);
    else
    {
        printf("\n\n  * * * * * * * * * * * *\n     TEN DAYS COMPLETE\n  * * * * * * * * * * * *\n  Your mayoral term has reached its conclusion.\n  The final assessment begins now...\n\n");
        (*GM).Finished = 1;
    }
    char wait;
    printf("  Press Enter to continue...\n");
    while ((wait = getchar()) != 10)
    {
        Clear_the_buffer();
        printf("  Press Enter to continue...\n");
    }
    if ((*GM).Day != 11)
        return 2;
    else
    {
        Final_score_calculation(GM);
        return 3;
    }
}
int Build(GameState *GM)
{
    int row, column;
    char building, back;
    printf("  ############# BUILD ############\n\n");

    printf("\n\n  Buildings:\n  (h)ouse  (f)arm  (s)hop  (p)ark (type (b)ack any time to go back.)\n\n  >Which building do you want to build:");
    scanf("%c", &building);
    Clear_the_buffer();
    if (building == 'b')
        return 0;
    if (building != 'h' && building != 'f' && building != 's' && building != 'p')
    {
        printf("  INVALID INPUT!\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }

    char row_char, column_char;
    printf("\n  >Which row do you want to build: ");
    scanf("%c", &row_char);
    Clear_the_buffer();
    if (row_char == 'b')
        return 0;
    row = row_char - 48;
    if (row >= 10 || row <= -1)
    {
        printf("\n  The row you have choosed is not in the range!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    printf("\n  >Which column do you want to build: ");
    scanf("%c", &column_char);
    Clear_the_buffer();
    if (column_char == 'b')
        return 0;
    column = column_char - 48;
    if (column >= 10 || column <= -1)
    {
        printf("\n  The column you have choosed is not in the range!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if ((*GM).Buildings[row][column] != '.')
    {
        printf("\n  This location is already occupied. You cannot build here!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if (Money_need(building) > (*GM).CurrentMoney)
    {
        printf("\n  You don't have enough money to build this building!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if (building == 'h')
    {
        (*GM).Count_Of_Houses_Day++;
        (*GM).Count_Of_Houses_Game_Build++;
    }
    if (building == 's')
    {
        (*GM).Count_Of_Shops_Day++;
        (*GM).Count_Of_Shops_Game_Build++;
    }
    if (building == 'p')
    {
        (*GM).Count_Of_Parks_Day++;
        (*GM).Count_Of_Parks_Game_Build++;
    }
    if (building == 'f')
    {
        (*GM).Count_Of_Farms_Day++;
        (*GM).Count_Of_Farms_Game_Build++;
    }
    (*GM).CurrentMoney -= Money_need(building);
    (*GM).Buildings[row][column] = building;
    (*GM).Buildings_Made_Row[(*GM).Count_Of_Buildings] = row;
    (*GM).Buildings_Made_Column[(*GM).Count_Of_Buildings] = column;
    (*GM).Buildings_Made[(*GM).Count_Of_Buildings] = building;
    (*GM).Count_Of_Buildings++;

    return 1;
}
int Demolish(GameState *GM)
{
    char row_char, column_char;
    int column;
    char building, back;
    printf("  ############# DEMOLISH ############\n\n");
    printf("\n  > Which row do you want to demolish (type (b)ack any time to go back.): ");
    scanf("%c", &row_char);
    Clear_the_buffer();
    if (row_char == 'b')
        return 0;
    int row = row_char - 48;

    if (row >= 10 || row <= -1)
    {
        printf("\n  The row you have choosed is not in the range!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    printf("\n  > Which column do you want to build: ");
    scanf("%c", &column_char);
    Clear_the_buffer();
    if (column_char == 'b')
        return 0;
    column = column_char - 48;
    if (column >= 10 || column <= -1)
    {
        printf("\n  The column you have choosed is not in the range!\n\n");
        int status = Build(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if ((*GM).Buildings[row][column] == '.')
    {
        printf("\n  This location is not built yet. You cannot demolish here!\n\n");
        int status = Demolish(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    int buildings_made_column[100];
    int buildings_made_row[100];
    char buildings_made[100];
    int cnt = 0;
    while ((*GM).Buildings_Made_Row[cnt] != row || (*GM).Buildings_Made_Column[cnt] != column)
    {
        buildings_made_column[cnt] = (*GM).Buildings_Made_Column[cnt];
        buildings_made_row[cnt] = (*GM).Buildings_Made_Row[cnt];
        buildings_made[cnt] = (*GM).Buildings_Made[cnt];
        cnt++;
    }

    while (cnt + 1 < (*GM).Count_Of_Buildings)
    {
        buildings_made_column[cnt] = (*GM).Buildings_Made_Column[cnt + 1];
        buildings_made_row[cnt] = (*GM).Buildings_Made_Row[cnt + 1];
        buildings_made[cnt] = (*GM).Buildings_Made[cnt + 1];
        cnt++;
    }
    (*GM).Count_Of_Buildings--;
    for (int i = 0; i < (*GM).Count_Of_Buildings; i++)
    {
        (*GM).Buildings_Made_Column[i] = buildings_made_column[i];
        (*GM).Buildings_Made_Row[i] = buildings_made_row[i];
        (*GM).Buildings_Made[i] = buildings_made[i];
    }
    if ((*GM).Buildings[row][column] == 'h' || (*GM).Buildings[row][column] == 'H')
    {
        (*GM).Count_Of_Houses_Day--;
        (*GM).Count_Of_Houses_Game_Demolish++;
    }
    if ((*GM).Buildings[row][column] == 's' || (*GM).Buildings[row][column] == 'S')
    {
        (*GM).Count_Of_Shops_Day--;
        (*GM).Count_Of_Shops_Game_Demolish++;
    }
    if ((*GM).Buildings[row][column] == 'f' || (*GM).Buildings[row][column] == 'F')
    {
        (*GM).Count_Of_Farms_Day--;
        (*GM).Count_Of_Farms_Game_Demolish++;
    }
    if ((*GM).Buildings[row][column] == 'p' || (*GM).Buildings[row][column] == 'P')
    {
        (*GM).Count_Of_Parks_Day--;
        (*GM).Count_Of_Parks_Game_Demolish++;
    }

    (*GM).Money_From_Demolition_In_A_Day += (Value_of_building((*GM).Buildings[row][column])) / 2;
    (*GM).CurrentMoney += (Value_of_building((*GM).Buildings[row][column])) / 2;
    (*GM).Buildings[row][column] = '.';
    return 1;
}
void Exit_Game_No_One()
{
    printf("  *******************************\n\n");
    printf("  Thank you for playing my game!\n\n");
    printf("  *******************************\n");
}
void Exit_Game(GameState *GM)
{
    char saved;
    if ((*GM).Is_Saved == 0)
    {
        printf("\n  You haven't saved this game.\n  Do you want to save game ? ((y)es or (n)o)");
        scanf("%c", &saved);
        Clear_the_buffer();
        if (saved == 'y')
        {
            printf("\n");
            Save_Game(GM);
            printf("  *******************************\n\n");
            printf("  Thank you for playing my game!\n\n");
            printf("  *******************************\n");
        }
        else
        {
            printf("\n");
            printf("  *******************************\n\n");
            printf("  Thank you for playing my game!\n\n");
            printf("  *******************************\n");
        }
    }
    else
    {
        printf("  *******************************\n\n");
        printf("  Thank you for playing my game!\n\n");
        printf("  *******************************\n");
    }
}

int Upgrade(GameState *GM)
{
    char row_char, column_char;
    int row, column;
    printf("  ############ UPGRADE ###########\n\n");
    printf("\n  > Which row do you want to upgrade (type (b)ack any time to go back.): ");
    scanf("%c", &row_char);
    Clear_the_buffer();
    if (row_char == 'b')
        return 0;
    row = row_char - 48;
    if (row >= 10 || row <= -1)
    {
        printf("\n  The row you have choosed is not in the range!\n\n");
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    printf("\n  > Which column do you want to upgrade: ");
    scanf("%c", &column_char);
    Clear_the_buffer();
    if (column_char == 'b')
        return 0;
    column = column_char - 48;
    if (column >= 10 || column <= -1)
    {
        printf("\n  The column you have choosed is not in the range!\n\n");
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if ((*GM).Buildings[row][column] == '.')
    {
        printf("\n  This location is not built yet. You cannot upgrade here!\n\n");
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    if ((*GM).Buildings[row][column] == 'H' || (*GM).Buildings[row][column] == 'S' || (*GM).Buildings[row][column] == 'P' || (*GM).Buildings[row][column] == 'F')
    {
        printf("\n  This location has already been upgraded!\n\n");
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }

    if (Money_need((*GM).Buildings[row][column] - 32) > (*GM).CurrentMoney)
    {
        printf("\n  You don't have enough money to upgrade this building!\n\n");
        int status = Upgrade(GM);
        if (status == 1)
            return 1;
        else
            return 0;
    }
    for (int i = 0; i < (*GM).Count_Of_Buildings; i++)
    {
        if ((*GM).Buildings_Made_Column[i] == column && (*GM).Buildings_Made_Row[i] == row)
            (*GM).Buildings_Made[i] -= 32;
    }

    if ((*GM).Buildings[row][column] == 'h')
        (*GM).Count_Of_Houses_Game_Upgrade++;
    if ((*GM).Buildings[row][column] == 's')
        (*GM).Count_Of_Shops_Game_Upgrade++;
    if ((*GM).Buildings[row][column] == 'f')
        (*GM).Count_Of_Farms_Game_Upgrade++;
    if ((*GM).Buildings[row][column] == 'p')
        (*GM).Count_Of_Parks_Game_Upgrade++;

    (*GM).CurrentMoney -= Money_need((*GM).Buildings[row][column] - 32);
    (*GM).Buildings[row][column] = (*GM).Buildings[row][column] - 32;
    return 1;
}

void Final_score_calculation(GameState *GM)
{
    double final_score = 0;
    final_score += (*GM).CurrentMoney;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] != '.')
                final_score += Value_of_building((*GM).Buildings[i][j]);
        }
    }
    int houses = 0, farms = 0, shops = 0, parks = 0;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] == 'h' || (*GM).Buildings[i][j] == 'H')
                houses++;
            if ((*GM).Buildings[i][j] == 's' || (*GM).Buildings[i][j] == 'S')
                shops++;

            if ((*GM).Buildings[i][j] == 'f' || (*GM).Buildings[i][j] == 'F')
                farms++;
            if ((*GM).Buildings[i][j] == 'p' || (*GM).Buildings[i][j] == 'P')
                parks++;
        }
    }
    (*GM).Final_score = final_score;
    printf("  ******************************");
    printf("\n\n  ***  FINAL SCORE  *** : %f\n\n", final_score);
    printf("  ******************************");
    printf("\n\n  Total Number of Demolitions : %d\n", (*GM).Count_Of_Houses_Game_Demolish + (*GM).Count_Of_Shops_Game_Demolish + (*GM).Count_Of_Farms_Game_Demolish + (*GM).Count_Of_Parks_Game_Demolish);
    printf("  Number of Houses that has been Demolished : %d\n", (*GM).Count_Of_Houses_Game_Demolish);
    printf("  Number of Shops that has been Demolished : %d\n", (*GM).Count_Of_Shops_Game_Demolish);
    printf("  Number of Parks that has been Demolished : %d\n", (*GM).Count_Of_Parks_Game_Demolish);
    printf("  Number of Farms that has been Demolished : %d\n\n", (*GM).Count_Of_Farms_Game_Demolish);
    printf("  ******************************");
    printf("\n\n  Total number of Builds : %d\n", (*GM).Count_Of_Houses_Game_Build + (*GM).Count_Of_Farms_Game_Build + (*GM).Count_Of_Shops_Game_Build + (*GM).Count_Of_Parks_Game_Build);
    printf("  Number of Houses that has been Built : %d\n", (*GM).Count_Of_Houses_Game_Build);
    printf("  Number of Shops that has been Built : %d\n", (*GM).Count_Of_Shops_Game_Build);
    printf("  Number of Parks that has been Built : %d\n", (*GM).Count_Of_Parks_Game_Build);
    printf("  Number of Farms that has been Built : %d\n\n", (*GM).Count_Of_Farms_Game_Build);
    printf("  ******************************\n\n");
    printf("  Number of Houses in DAY 10 : %d\n", houses);
    printf("  Number of Shops in DAY 10 : %d\n", shops);
    printf("  Number of Parks in DAY 10 : %d\n", parks);
    printf("  Number of Farms in DAY 10 : %d\n", farms);
    printf("\n  *******************************\n\n");
    printf("  Total number of Upgrades : %d\n", (*GM).Count_Of_Houses_Game_Upgrade + (*GM).Count_Of_Farms_Game_Upgrade + (*GM).Count_Of_Shops_Game_Upgrade + (*GM).Count_Of_Parks_Game_Upgrade);
    printf("  Number of Houses that has been Upgraded : %d\n", (*GM).Count_Of_Houses_Game_Upgrade);
    printf("  Number of Shops that has been Upgraded : %d\n", (*GM).Count_Of_Shops_Game_Upgrade);
    printf("  Number of Parks that has been Upgraded : %d\n", (*GM).Count_Of_Parks_Game_Upgrade);
    printf("  Number of Farms that has been Upgraded : %d\n\n", (*GM).Count_Of_Farms_Game_Upgrade);

    printf("\n  *******************************\n\n");
    printf("  Thank you for playing my game!\n\n");
    printf("  *******************************\n\n\n\n\n\n\n");
    char wait;
    printf("\n  Press Enter to continue...\n");
    while ((wait = getchar()) != 10)
    {
        Clear_the_buffer();
        printf("  Press Enter to continue...\n");
    }
    Save_Game(GM);
    First_Menu();
}
void Continue_Game()
{
    printf("  ===============================\n");
    char name1[100];
    char pass1[100];
    printf("  Please enter your name: ");
    scanf("%s", name1);
    Clear_the_buffer();
    printf("  Please enter your password: ");
    scanf("%s", pass1);
    Clear_the_buffer();

    FILE *f;
    int count;
    int check = 0;
    GameState GM;
    f = fopen("database", "rb");
    fread(&count, sizeof(int), 1, f);
    for (int i = 0; i < count; i++)
    {
        fread(&GM, sizeof(GameState), 1, f);
        if (strcmp(GM.Firstname, name1) == 0)
        {
            check = 1;
            break;
        }
    }
    fclose(f);
    if (check == 0)
    {
        printf("\n\n  ERROR: No saved game found for player **%s**.\n", name1);
        printf("  You haven't played the game with this name yet.\n\n");

        printf("  Possible reasons:\n");
        printf("  1. You entered the name incorrectly.\n");
        printf("  2. You haven't saved any game with this name.\n\n");
        First_Menu();
    }
    else
    {
        if (strcmp(GM.Password, pass1) != 0)
        {
            printf("\n  YOUR PASSWORD IS WRONG!\n\n");
            First_Menu();
        }
        else
        {
            FILE *db;
            int count;
            GameState GM;
            db = fopen("database", "rb");
            fread(&count, sizeof(int), 1, db);
            for (int i = 0; i < count; i++)
            {
                fread(&GM, sizeof(GameState), 1, db);
                if (strcmp(GM.Firstname, name1) == 0)
                    break;
            }
            fclose(db);

            printf("\n  Welcome Back **%s**\n\n", GM.Firstname);
            printf("  The Game is loading...\n");
            char wait;
            printf("\n  Press Enter to continue...\n");
            while ((wait = getchar()) != 10)
            {
                Clear_the_buffer();
                printf("  Press Enter to continue...\n");
            }
            if (GM.Finished == 1)
            {
                printf("\n  COMPLETED GAME DETECTED! \n");
                printf("  ------------------------------\n");
                printf("  Player: %s\n", GM.Firstname);
                printf("  Status: You have already finished this game!\n\n");
                First_Menu();
            }
            else
                Game_Engine(&GM);
        }
    }
}
void my_sort(GameState players_finished[], int count_finished)
{
    for (int i = 0; i < count_finished; i++)
    {
        for (int j = 0; j < count_finished - i - 1; j++)
        {
            if (players_finished[j].Final_score > players_finished[j + 1].Final_score)
            {
                GameState tmp = players_finished[j + 1];
                players_finished[j + 1] = players_finished[j];
                players_finished[j] = tmp;
            }
        }
    }
}
void Save_Game(GameState *GM)
{
    printf("  ############ SAVE GAME ###########\n\n");
    char name[100];
    int index = 0;
    char *p = (*GM).Firstname;
    while (*p != '\0')
    {
        name[index] = *p;
        p++;
        index++;
    }
    name[index] = '.';
    index++;
    name[index] = 't';
    index++;
    name[index] = 'x';
    index++;
    name[index] = 't';
    index++;
    name[index] = '\0';
    FILE *f = fopen(name, "w");
    fprintf(f, "%s\n", (*GM).Firstname);
    fprintf(f, "%d\n", (*GM).Day);
    fprintf(f, "%f\n", (*GM).CurrentMoney);
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if ((*GM).Buildings[i][j] == '.')
                fprintf(f, "%c  ", (*GM).Buildings[i][j]);
            else
                fprintf(f, "%c ", (*GM).Buildings[i][j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);

    FILE *db;
    int count;

    db = fopen("database", "rb");
    fread(&count, sizeof(int), 1, db);
    int check = 0;
    int count_finished = 0;

    GameState GM1;
    GameState players[count + 1];
    GameState players_finished[count + 1];
    for (int i = 0; i < count; i++)
    {
        fread(&GM1, sizeof(GameState), 1, db);
        players[i] = GM1;
        if (GM1.Finished == 1)
        {
            players_finished[count_finished] = GM1;
            count_finished++;
        }
        if (strcmp(GM1.Firstname, (*GM).Firstname) == 0)
            check = 1;
    }
    if (!check)
    {
        players[count] = *GM;
        count++;
        if ((*GM).Finished == 1)
        {
            players_finished[count_finished] = *GM;
            count_finished++;
        }
    }
    else
    {
        players[(*GM).Nth_player - 1] = *GM;
        if ((*GM).Finished == 1)
        {
            players_finished[count_finished] = *GM;
            count_finished++;
        }
    }
    fclose(db);
    my_sort(players_finished, count_finished);
    db = fopen("database", "wb");
    fwrite(&count, sizeof(int), 1, db);
    for (int i = 0; i < count; i++)
        fwrite(&(players[i]), sizeof(GameState), 1, db);
    fclose(db);

    FILE *address = fopen("leaderboard.txt", "w");
    if (count_finished >= 10)
    {
        for (int i = count_finished - 1; i >= count_finished - 10; i--)
            fprintf(address, "Player: %s    Final score: %f\n", (players_finished[i]).Firstname, (players_finished[i]).Final_score);
    }
    else
    {
        for (int i = count_finished - 1; i >= 0; i--)
            fprintf(address, "Player: %s    Final score: %f\n", (players_finished[i]).Firstname, (players_finished[i]).Final_score);
    }
    fclose(address);
    printf("  Your game has been saved successfully!\n\n");
    (*GM).Is_Saved = 1;
}