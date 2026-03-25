#include<stdio.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>

// i inserted these COLOR CODES (ANSI)
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define BOLD    "\033[1m"

// TO RUN ON ANY PLATFORM PROPERLY CLEAR SCREEN & SLEEP
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#define CLEAR "cls"
void sleep_ms(int ms){ Sleep(ms); }
#else
#include <unistd.h>
#define CLEAR "clear"
void sleep_ms(int ms){ usleep(ms * 1000); }
#endif

//i inserted health bar to make the game look more engaging
void show_health_bar(int health){
    if(health < 0) health = 0;
    if(health > 100) health = 100;
    int bars = health / 5;  // 0..20

    if(health > 60) printf(GREEN);
    else if(health > 30) printf(YELLOW);
    else printf(RED);

    printf("[");
    for(int i = 0; i < bars; i++) printf("|");
    for(int i = bars; i < 20; i++) printf(".");
    printf("] %d%%", health);

    printf(RESET);
}

int max_health=100;
int score1=0;
int score2=0;
int player_health1=100;
int player_health2=100;
int answer;
int correct;
int Choice;  // taken for easy medium and hard  game panel();
char logged_in_email[40];
// i inseted a permanent status panel for both players
void print_status(char* player1, char* player2) {
    printf("====================================================\n");
    printf("%s Health: ", player1);
    show_health_bar(player_health1);
    printf(" | Score: %d\n", score1);

    printf("%s Health: ", player2);
    show_health_bar(player_health2);
    printf(" | Score: %d\n", score2);
    printf("====================================================\n\n");
}

void menu();   // shows the menu of game
void Register();
void login();
void exitgame();
void Game_rules();
void Game_panel();
void Easy();
void Medium();
void Hard();
int player_turn(int choice);
void game_again(int Choice);


// Saves the user's game results to the file
void save_game_info(char* email, char* player1, char* player2, int score1, int score2, char* winner){
    FILE *filePtr = fopen("Register.txt", "r");
    FILE *tempPtr = fopen("Temp.txt", "w"); // temporary file
    char fileEmail[40], filePassword[40], fPlayer1[40], fPlayer2[40], fWinner[40];
    int fScore1, fScore2;

    if(filePtr == NULL || tempPtr == NULL){
        printf("Error opening file!\n");
        return;
    }

    while(fscanf(filePtr, "%s %s %s %s %d %d %s", fileEmail, filePassword, fPlayer1, fPlayer2, &fScore1, &fScore2, fWinner) != EOF){
        if(strcmp(fileEmail, email) == 0){
            fprintf(tempPtr, "%s %s %s %s %d %d %s\n", fileEmail, filePassword, player1, player2, score1, score2, winner);
        } else {
            fprintf(tempPtr, "%s %s %s %s %d %d %s\n", fileEmail, filePassword, fPlayer1, fPlayer2, fScore1, fScore2, fWinner);
        }
    }

    fclose(filePtr);
    fclose(tempPtr);

    remove("Register.txt");
    rename("Temp.txt", "Register.txt");
}

int main(){
	
	menu();
	srand(time(0));
	return 0;
}


void menu(){
	system(CLEAR);  
   printf("\n\033[1;35m  __  __       _   _       ____                         \n");
    printf(" |  \\/  | __ _| |_| |__   / ___| __ _ _ __ ___   ___   \n");
    printf(" | |\\/| |/ _` | __| '_ \\ | |  _ / _` | '_ ` _ \\ / _ \\  \n");
    printf(" | |  | | (_| | |_| | | || |_| | (_| | | | | | |  __/  \n");
    printf(" |_|  |_|\\__,_|\\__|_| |_| \\____|\\__,_|_| |_| |_|\\___|  \033[0m\n\n");

	int choice;  // this is a choice for menu
	printf("\n\n\n\033[1;36m)------------------------------------( \033[1;32mRegister Or Login Via Email and Password\033[1;36m )--------------------------------------(\033[0m\n");
	printf("\n");
	printf("\n");
	printf("1-----> Register\n");
	printf("2-----> login\n");
	printf("3-----> exit");
	printf("\n");
	printf("\n");
	printf("Enter the choice : ");
	
	if (scanf("%d", &choice) != 1) {
    printf("Invalid input! Enter a number.\n");
    while(getchar() != '\n');  // clear buffer
    menu(); // call menu again
}
	else if(choice!=1 && choice!=2 && choice!=3){
	printf("Invalid input! Enter a number.\n");
    menu();
}
	else if(choice==1){
		Register();
	}
	else if(choice==2){
		login();
	}
	else if(choice==3){
		 exitgame();
	}
  	return;
}
void Register(){
	system(CLEAR);  
printf("\n\n\n\033[1;35m)------------------------------------( \033[1;36mRegister Menu\033[1;35m )--------------------------------------(\033[0m\n");
	printf("\n");
	char email[40];
	printf("Enter the Email : ");
	scanf("%s",email);
	char password[40];
	printf("password : ");
	scanf("%s",password);
	while(getchar() != '\n');
	char confirm_password[40];
	printf("Confirm password : ");
	scanf("%s",confirm_password);
	while(getchar() != '\n');


	if(strcmp(password,confirm_password)==0){ /// confirom password
	FILE *filePtr = fopen("Register.txt", "a");
	if(filePtr == NULL){
    printf("Error opening file!\n");
    return;
}
	fprintf(filePtr, "%s %s %s %s %d %d %s\n", email, password, "None", "None", 0, 0, "None");
	fclose(filePtr);
	strcpy(logged_in_email, email);
	printf("Successfully Registered\n");
	Sleep(1000);  // stop the screen for 1 seconds
	Game_rules();
	
	}
	else{
		printf("You Entered Wrong Password ! Please Enter the correct password");
		Sleep(2000);
		Register();
		
	}	
	
}
void Game_rules(){
	system(CLEAR); 
	char start[10];
	printf("\033[1;34mGame Rules: \n\n\033[0m");
	printf("-> Two Players (X  O) will Play the Game\n\n");
	printf("-> One Turn for each Player (X O)\n\n");
	printf("-> Each player Will answer correct their Health will remain same \n\n");
	printf("-> If Each of player will give answer wrong their health decreases");
	printf("\n\n\033[1;34mGuide:\n\033[0m\n");
	printf("\033[0;32mGo\033[0m   --> Start the Game\n\033[0;32mMain\033[0m --> to go Main Menu\n\nType: ");
	scanf("%s",start);
	if(strcmp(start,"Go")==0 ||strcmp(start,"go")==0 ){
		Game_panel();
	}
	else{
		menu();
	}	
}
void Game_panel(){
	system(CLEAR); 
printf("\n\n\n\033[1;35m)------------------------------------( \033[1;36mSelection Level of Difficulty\033[1;35m )--------------------------------------(\033[0m\n");
	printf("\n");
	printf("\n");
	printf("\033[1;36m1-----> \033[1;35mEasy\033[0m\n");
	printf("\033[1;36m2-----> \033[1;35mMedium\033[0m\n");
	printf("\033[1;36m3-----> \033[1;35mHard\033[0m\n");

	printf("\n");
	printf("Enter your choice : ");
	
	if(scanf("%d", &Choice) != 1) {
  	printf("Invalid input! Enter a number.\n");
  	while(getchar() != '\n');  // clear buffer
    Game_panel();
}
	else if(Choice!=1 && Choice!=2 && Choice!=3){
	printf("Invalid input! Enter a number.\n");
    Game_panel();
}
	
	else if(Choice==1){
		Easy();
	}
	else if(Choice==2){
		Medium();
	}
	else if(Choice==3){
		Hard();
	}
}
//which gives auto-turns, colored Correct/Wrong, health bars, and correct answer display
void Easy() {
    system(CLEAR); 
    player_health1 = max_health;
    score1 = 0;
    player_health2 = max_health;
    score2 = 0;
    int turn = 1;
    char player1[40], player2[40];

    printf("Enter the first player name: ");
    scanf("%s", player1);
    printf("Enter the second player name: ");
    scanf("%s", player2);

    while(player_health1 > 0 && player_health2 > 0) {
    sleep_ms(1000);
    system(CLEAR);

    print_status(player1, player2);

    if(turn == 1) {
        printf("%s's turn:\n", player1);
        player_turn(Choice);

        if(answer == correct) {
            score1 += 20;
            printf(GREEN "Correct! " RESET);
        } else {
            player_health1 -= 20;
            if(player_health1 < 0) player_health1 = 0;
            printf(RED "Wrong! " RESET "\nCorrect Answer Was: %d\n", correct);
            
        }
    } else {
        printf("%s's turn:\n", player2);
        player_turn(Choice);

        if(answer == correct) {
            score2 += 20;
            printf(GREEN "Correct! " RESET);
        } else {
            player_health2 -= 20;
            if(player_health2 < 0) player_health2 = 0;
            printf(RED "Wrong! " RESET "\nCorrect Answer Was: %d\n", correct);
            
        }
    }

    turn = (turn == 1) ? 2 : 1;
}

	char winner[40];
    if(player_health1 <= 0) 
	strcpy(winner, player2);
    else strcpy(winner, player1);
	save_game_info(logged_in_email, player1, player2, score1, score2, winner);


    if(player_health1 <= 0) {
        printf("\n%s lost the game!\n", player1);
        printf("%s won the game!\n", player2);
        	Sleep(2000);
        game_again(Choice);
    } else {
        printf("\n%s lost the game!\n", player2);
         printf("%s won the game!\n", player1); 
        	Sleep(2000);
        game_again(Choice);
    }
}
 

	int player_turn(int Choice){           
	getchar();

	int max_number;
	int num1;
	int num2;
	if(Choice==1){
	num1 = rand() % 10 + 1; // 1 to 10
    num2 = rand() % 10 + 1; // 1 to 10
    }
    else if(Choice==2){
    num1 = rand() % 100 + 1; // 1 to 100
    num2 = rand() % 100 + 1; // 1 to 100
    }
    else if(Choice==3){
    num1 = rand() % 1000 + 1; // 1 to 1000
    num2 = rand() % 1000 + 1; // 1 to 1000
    }
    
	
    char op;
    int op_choice;
    if(Choice==1) 
	op_choice = rand() % 4; // 0,1,2,3
    else if(Choice==2)
	op_choice = rand()% 6;
    else if(Choice==3)
	op_choice = rand()% 9;
    
	
	if(op_choice == 0) {    // handle operations
    op = '+'; 
	correct = num1 + num2; 	
	printf("Question: %d %c %d = ?\n", num1, op, num2);
	scanf("%d", &answer);
	}
	else if(op_choice == 1) { 
	op = '-'; 
	correct = num1 - num2; 
	printf("Question: %d %c %d = ?\n", num1, op, num2);
	scanf("%d", &answer);
	}
    else if(op_choice == 2) { 
	op = '*'; 
	correct = num1 * num2; 
	printf("Question: %d %c %d = ?\n", num1, op, num2);
	scanf("%d", &answer);
	}
   	else if(op_choice == 3) {
   	op = '/'; 
	num1 = num1 * num2; correct = num1 / num2; 
	printf("Question: %d %c %d = ?\n", num1, op, num2);
	scanf("%d", &answer);
	}
	else if(op_choice == 4){
	correct = 1;
    for(int i = 0; i < num2; i++) 
	correct *= num1;	
	printf("Question: %d ^ %d = ?\n", num1, num2);
    scanf("%d", &answer);
	}
	else if(op_choice == 5){  // Square root
    correct = 1;
    while(correct * correct <= num1)
        correct++;
    correct--;  // integer part of sqrt(num1)
    printf("Question: v%d = ? (integer part)\n", num1);
    scanf("%d", &answer);
}

	
	 else if(op_choice >= 6 && op_choice <= 8) {
	 	int angles[5] = {0, 30, 45, 60, 90};
        num1 = angles[rand() % 5];
        
        if(op_choice == 6) { 
         printf("Question: sin(%d°) = ? (integer approximation)\n", num1);
            if(num1 == 0)
                correct = 0;
            else
                correct = 1; // all other allowed angles
            scanf("%d", &answer);
        }
        else if(op_choice == 7) { // cos
            printf("Question: cos(%d°) = ? (integer approximation)\n", num1);
            if(num1 == 90)
                correct = 0;
            else
                correct = 1; // all other allowed angles
            scanf("%d", &answer);
        }
        else if(op_choice == 8) { // tan
            printf("Question: tan(%d°) = ? (integer approximation)\n", num1);
            if(num1 == 0)
                correct = 0;
            else if(num1 == 45)
                correct = 1;
            else
                correct = 1; // approximate for other angles
            scanf("%d", &answer);
        }
    }
	  return Choice;
}

void Medium(){
	system(CLEAR); 
	Choice=2;
	Easy();
	
}
void Hard(){
	system(CLEAR); 
	Choice=3;
	Easy();
	
}

void game_again(int Choice){
    system(CLEAR); 
    char select;
    printf("Enter Y for play again the game and N for Over the game: ");
    scanf(" %c",&select); 

    if(select=='Y' || select=='y'){
        if(Choice==1) 
		Easy();
        else if(Choice==2) 
		Medium();
        else if(Choice==3) 
		Hard();
    } 
	else if(select=='N' || select=='n'){
    exitgame();
    } 
	else {
        printf("Invalid input! Please enter Y or N.\n");
        game_again(Choice);
    }
}

void exitgame(){
	system(CLEAR); 
	printf("You Quite the game");
	exit(0);
}
void login() {
    system(CLEAR);
    char email[40], password[40];
    char fileEmail[40], filePassword[40], player1[40], player2[40], winner[40];
    int score1, score2;

    printf("Enter your Email: ");
    scanf("%s", email);
    printf("Enter your Password: ");
    scanf("%s", password);

    FILE *filePtr = fopen("Register.txt", "r");
    if(filePtr == NULL) {
        printf("No registered users found! Please register first.\n");
        menu();
        return;
    }

    int found = 0;
    while(fscanf(filePtr, "%s %s %s %s %d %d %s", fileEmail, filePassword, player1, player2, &score1, &score2, winner) != EOF) {
        if(strcmp(email, fileEmail) == 0 && strcmp(password, filePassword) == 0) {
            found = 1;
            break;
        }
    }
    fclose(filePtr);

    if(found) {
        printf("\nLogin successful!\n\n");
        printf("Email: %s\n", fileEmail);
        printf("Password: %s\n", filePassword);
        printf("Player 1: %s\n", player1);
        printf("Player 2: %s\n", player2);
        printf("Score %s: %d\n", player1, score1);
        printf("Score %s: %d\n", player2, score2);
        printf("Winner: %s\n\n", winner);
        Sleep(5000);

        strcpy(logged_in_email, fileEmail);
        Game_rules();
    } else {
        printf("\nInvalid Email or Password!\n\n");
        menu();
    }
}


	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	



