#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define CAPTCHA 51278
#define FILENAME "parties.txt"


int registration();
int validateEmail(char email[]);
int validatePassword(char password[]);
void voteForParty();
int login();
void displayResults();

int main()
{
    int choice;


    printf("Online system \n");
    printf("1 for Registration\n");
    printf("2 for Login in\n");
    scanf("%d", &choice);


    if(choice == 1)
	{
        if(registration())
		{
            printf("Registration successful u can login in now\n");
            
            if (login())
			{
                voteForParty();
            }
        }
    }
    
    else if(choice == 2)
	{
        login();
    }
    else
	{
        printf("Invalid choice\n");
    }

    printf("Program done\n");
    return 0;

}


int registration()
{
    char username[50];
    char email[100];
    char password[50];
    char cnic[20];
    int captchaInput;

    printf("User Registration\n");

    printf("Enter username:");
    scanf(" %[^\n]",username);

    printf("Enter CNIC number:");
    scanf("%s", cnic);


    int len = strlen(cnic);
    int i;
    for(i = 0; i < len; i++)
	{
        if(!isdigit(cnic[i]))
		{
            printf("Only digits allowed\n");
            return 0;
        }
        
        
    }
    if(len != 13)
	{
        printf("Must be 13 digits\n");
        return 0;
    }


    printf("Enter email address:");
    scanf("%s", email);
    if(!validateEmail(email))
	{
        printf("Invalid email format\n");
        return 0;
    }

    printf("Create a strong password:");
    scanf("%s", password);
    if(!validatePassword(password))
	{
        printf("Password must contain at least one uppercase, one lowercase, one digit, and one special character\n");
        return 0;
    }


    printf("Write this num %d \n", CAPTCHA);
    scanf("%d", &captchaInput);


    if(captchaInput != CAPTCHA)
	{
        printf("Captcha failed try again\n");
        return 0;
    }
    FILE *userFile = fopen("users.txt","a");  
    if(userFile == NULL)
	{
        printf("Error\n");
        
        return 0;
    }

    fprintf(userFile, "Username: %s\n", username);
    fprintf(userFile, "CNIC: %s\n", cnic);
    fprintf(userFile, "Email: %s\n", email);
    fprintf(userFile, "Password: %s\n", password);
    fprintf(userFile, "\n"); 


    fclose(userFile);

    printf("Registration successful data is stored \n");

    return 1;
}

int validateEmail(char email[])
{
    int at = 0, dot = 0;
    int i;
    for(i = 0; email[i]; i++)
	{
        if(email[i] == '@')at++;
        else if (email[i] == '.') dot++;
    }

    if(at == 1 && dot >= 1) return 1;
    
    return 0;
}


int validatePassword(char password[])
{
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    int i;

    for(i = 0; password[i]; i++)
	{
        if(isupper(password[i])) hasUpper = 1;
        else if(islower(password[i])) hasLower = 1;
        else if(isdigit(password[i])) hasDigit = 1;
        else hasSpecial = 1;
    }

    return(hasUpper && hasLower && hasDigit && hasSpecial);
}

void voteForParty()
{
    FILE *fp = fopen(FILENAME,"r");
    if (fp == NULL)
	{
        printf("Read error party file\n");
        return;
        
        
    }

    char parties[10][100];
    int votes[10];
    int count = 0;

    while(fgets(parties[count], sizeof(parties[count]), fp) != NULL)
	{
        parties[count][strcspn(parties[count], "\r\n")] = 0;

        if(fscanf(fp, "%d\n", &votes[count]) != 1)
		{
            printf("File format error near party %d\n", count + 1);
            fclose(fp);
            return;
        }

        count++;
    }
    fclose(fp);

    printf("Available Parties\n");
    int i;
    for (i = 0; i < count; i++)
	{
        printf("%d %s Current votes: %d \n", i + 1, parties[i], votes[i]);
    }

    int choice;
    printf("Enter party number:");
    scanf("%d", &choice);

    if(choice < 1 || choice > count)
	{
        printf("Invalid choice\n");
        return;
    }

    votes[choice - 1]++;

    fp = fopen(FILENAME, "w");
    if(fp == NULL)
	{
        printf("Error updating file\n");
        return;
    }

    for(i = 0; i < count; i++)
	{
        fprintf(fp, "%s\n%d\n", parties[i], votes[i]);
    }

    fclose(fp);

    printf("You have successfully voted for %s \n", parties[choice - 1]);

    displayResults();
}


void displayResults()
{
    FILE *fp = fopen(FILENAME,"r");
    if (fp == NULL)
	{
        printf("Error reading party file\n");
        return;
    }

    char party[100];
    int votes;

    printf("Election Result\n");

    while(fgets(party, sizeof(party), fp))
	{
        party[strcspn(party,"\r\n")] = 0;
        if(fscanf(fp, "%d\n", &votes) == 1)
		{
            printf("%s: %d votes\n", party, votes);
        }else{
            printf("File format error.\n");
            break;
        }
    }
    

    fclose(fp);
}

int login()
{
    char email[100];
    char password[50];

    printf("Login\n");
    printf("Enter email:");
    scanf("%s",email);


    printf("Enter password:");
    scanf("%s", password);

    FILE *userFile = fopen("users.txt", "r");
    if(userFile == NULL)
	{
        printf("Error file did not open\n");
        return 0;
    }

    char fileEmail[100],filePassword[50];
    char line[200];

    while (fgets(line, sizeof(line), userFile))
	{
        if(strncmp(line, "Email:", 6) == 0){
            sscanf(line, "Email: %s", fileEmail);
        }

        if(strncmp(line, "Password:", 9) == 0)
		{
            sscanf(line, "Password: %s", filePassword);

            if(strcmp(email, fileEmail) == 0 && strcmp(password, filePassword) == 0)
			{
                fclose(userFile);
                printf("Login successful\n");
                printf("Display result \n");
                displayResults(); 
                return 1;
            }
        }
    }

    fclose(userFile);
    printf("Incorrect Email or Password \n");
    return 0;
}