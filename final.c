#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Struct node for saving player names
struct Node {
	char name[50];
	char year[20];
	int age;
	int kitNo;
	struct Node *next;
};
typedef struct Node Node;

//Avoid function call errors
Node* createNode(char name[], char year[], int age, int num);
void teamMembers(Node *ptr);
void save(Node *head, int mem, int sportNo, char teamName[]);
void takeTeam(int mem, int sportNo, char teamName[]);
void addTeam();
void addPlayer();
void searchPlayer();
void makeSlots();
void selectMenu();

//Function for creating nodes
Node* createNode(char name[], char year[], int age, int num) {
	Node *ptr = (Node *) malloc (sizeof(Node));
	strcpy(ptr->name, name);
	strcpy(ptr->year, year);
	ptr->age = age;
	ptr->kitNo = num;
	ptr->next = NULL;
	return ptr;
}

//Printing saved player names
void teamMembers(Node *ptr) {
	int i = 1;
	while (ptr != NULL) {
		printf("%d -\n", i);
		printf("Name - %s\n", ptr->name);
		printf("Year - %s\n", ptr->year);
		printf("Age - %d\n", ptr->age);
		printf("Kit num - %d\n", ptr->kitNo);
		ptr = ptr->next;
		i++;
	}
}

//Function to save data in corresponding TXT file
void save(Node *head, int mem, int sportNo, char teamName[]) {
	FILE *fdw;
	Node *ptr = head;
	
	if (sportNo == 1) {
		fdw = fopen("volleyball.txt", "a"); //using 'a' means append (avoiding overwrite)
	} else if (sportNo == 2) {
		fdw = fopen("kabaddi.txt", "a");
	} else if (sportNo == 3) {
		fdw = fopen("basketball.txt", "a");
	}
	
	if (fdw == NULL) {
		printf("open failed\n");
		return;
	}
	
	fprintf(fdw, "Team Name : %s\n", teamName);
	fprintf(fdw, "Number of team members : %d\n", mem);
	
	while (ptr != NULL) {
		fprintf(fdw, "Name : %s\n", ptr->name);
		fprintf(fdw, "Year : %s\n", ptr->year);
		fprintf(fdw, "Age : %d\n", ptr->age);
		fprintf(fdw, "Kit Number : %d\n", ptr->kitNo);
		fprintf(fdw, "-------------------------\n");
		ptr = ptr->next;
	}
	fprintf(fdw, "*************************\n");
	fprintf(fdw, "\n");
	
	fclose(fdw);
	
	printf("\nData saved\n");
}

//Take team member names using Linked list
void takeTeam(int mem, int sportNo, char teamName[]) {
	int i = 0, num, age;
	char name[50];
	char year[20];
	printf("Enter Information of all players :\n");
	printf("%d -\n", i + 1);
	//Name
	printf("Enter Full Name : ");
	while (getchar() != '\n'); // for 1st one
	fgets(name, sizeof(name), stdin);
	name[strcspn(name, "\n")] = '\0'; // remove newline
	//Year
	printf("Enter Year (FY, SY, TY, Final) : ");
	scanf("%s", year);
	//Age
	printf("Enter age : ");
	scanf("%d", &age);
	//Kit Number
	printf("Enter kit number : ");
	scanf("%d", &num);

	//Creating Node
	Node *head = createNode(name, year, age, num);
	Node *p = head;
	i++;
	while (i < mem) {
		printf("%d -\n", i + 1);
		//Name
		printf("Enter Full Name : ");
		while (getchar() != '\n'); // for 1st one
		fgets(name, sizeof(name), stdin);
		name[strcspn(name, "\n")] = '\0'; // remove newline
		//Year
		printf("Enter Year (FY, SY, TY, Final) : ");
		scanf("%s", year);
		//Age
		printf("Enter age : ");
		scanf("%d", &age);
		//Kit Number
		printf("Enter kit number : ");
		scanf("%d", &num);
		//Creating Node
		Node *ptr = createNode(name, year, age, num);
		p->next = ptr;
		p = ptr;
		i++;
	}
	
	printf("\n#Recorded team members as :\n");
	teamMembers(head);
	
	save(head, mem, sportNo, teamName);
}

//Add Team Menu
void addTeam() {
	int n, mem;     //mem is for the team memebers for game
	char teamName[30];
	
	printf("Select the sport by choosing corresponding number :\n");
	printf("1 - Volleyball\n2 - Kabbadi\n3 - Basketball\n");
	printf("Select the number : ");
	scanf("%d", &n);
	switch (n) {
		case 1:
			printf("--------------------- Volleyball ---------------------\n");
			break;
		case 2:
			printf("---------------------- Kabbadi ------------------------\n");
			break;
		case 3:
			printf("--------------------- Basketball ----------------------\n");
			break;
		default:
			printf("Enter valid number\n");			
			return;			
	}
	
	printf("Enter Team Name:\n");
	while (getchar() != '\n'); // for 1st one
	fgets(teamName, sizeof(teamName), stdin);
	teamName[strcspn(teamName, "\n")] = '\0'; // remove newline
	
	printf("Enter number of team members:\n");
	scanf("%d", &mem);
	
	if (mem > 0) {
		takeTeam(mem, n, teamName);
	} else {
		printf("\nEnter valid number of players\n");
	}
	
	printf("\nDo you want to continue? (1 = yes, 0 = no) : ");
	int x;
	scanf("%d", &x);
	printf("\n");
	if (x == 1) {
		selectMenu();
	} else if (x == 0) {
		return;
	}
}

//Add player Menu
void addPlayer() {
	int sportNo;
	char teamName[30];
	FILE *fd;
	
	printf("Select the sport by choosing corresponding number :\n");
	printf("1 - Volleyball\n2 - Kabbadi\n3 - Basketball\n");
	printf("Select the number : ");
	scanf("%d", &sportNo);
	switch (sportNo) {
		case 1:
			printf("--------------------- Volleyball ---------------------\n");
			break;
		case 2:
			printf("---------------------- Kabbadi ------------------------\n");
			break;
		case 3:
			printf("--------------------- Basketball ----------------------\n");
			break;
		default:
			printf("Enter valid number\n");			
			return;			
	}
	
	printf("Enter Team Name:\n");
	while (getchar() != '\n'); // for 1st one
	fgets(teamName, sizeof(teamName), stdin);
	teamName[strcspn(teamName, "\n")] = '\0'; // remove newline
	
	int age, num;
	char name[50], year[20];
	printf("Enter Full Name : ");
	fgets(name, sizeof(name), stdin);
	name[strcspn(name, "\n")] = '\0'; // remove newline
	printf("Enter Year (FY, SY, TY, Final) : ");
	scanf("%s", year);
	printf("Enter age : ");
	scanf("%d", &age);
	printf("Enter kit number : ");
	scanf("%d", &num);
	
	if (sportNo == 1) {
		fd = fopen("volleyball.txt", "r");
	} else if (sportNo == 2) {
		fd = fopen("kabaddi.txt", "r");
	} else if (sportNo == 3) {
		fd = fopen("basketball.txt", "r");
	}
	
	if (fd == NULL) {
		printf("open failed\n");
		return;
	}
	
	FILE *temp = fopen("temp.txt", "w");
	if (temp == NULL) {
		printf("open failed\n");
		return;
	}
	
	char line[200];
	int found = 0;
	
	while (fgets(line, sizeof(line), fd)) {
	
		if (found == 0 && strstr(line, "Team Name :") != NULL && strstr(line, teamName) != NULL) {
			found = 1;
			fputs(line, temp);
			continue;
		}	
		
		//Increasing number of team members by 1
		if (found == 1 && strstr(line, "Number of team members :") != NULL) {
			int mem;
			sscanf(line, "Number of team members : %d", &mem);
			mem++;
			fprintf(temp, "Number of team members : %d\n", mem);
			continue;
		}
			
		if (found == 1 && strstr(line, "*************************") != NULL) {
			fprintf(temp, "Name : %s\n", name);
			fprintf(temp, "Year : %s\n", year);
			fprintf(temp, "Age : %d\n", age);
			fprintf(temp, "Kit Number : %d\n", num);
			fprintf(temp, "-------------------------\n");
			
			fputs(line, temp);
			found = 2;	//IMP -> then only we add data
			continue;	
		}
			
		fputs(line, temp);    //storing current line to temp file
	}
	
	fclose(fd);
	fclose(temp);
	
	if (found == 0) {
		printf("Team not found\n");
	} else if (found == 2) {
		if (sportNo == 1) {
			remove("volleyball.txt");
			rename("temp.txt", "volleyball.txt");
		} else if (sportNo == 2) {
			remove("kabaddi.txt");
			rename("temp.txt", "kabaddi.txt");
		} else if (sportNo == 3) {
			remove("basketball.txt");
			rename("temp.txt", "basketball.txt");
		}
	
		printf("Player name added successfully to %s\n", teamName);
	}	
	
	printf("\nDo you want to continue? (1 = yes, 0 = no) : ");
	int x;
	scanf("%d", &x);
	printf("\n");
	if (x == 1) {
		selectMenu();
	} else if (x == 0) {
		return;
	}
}

//Search Player Menu
void searchPlayer() {
	int sportNo;
	char teamName[30];
	FILE *fd;
	
	printf("Select the sport by choosing corresponding number :\n");
	printf("1 - Volleyball\n2 - Kabbadi\n3 - Basketball\n");
	printf("Select the number : ");
	scanf("%d", &sportNo);
	switch (sportNo) {
		case 1:
			printf("--------------------- Volleyball ---------------------\n");
			break;
		case 2:
			printf("---------------------- Kabbadi ------------------------\n");
			break;
		case 3:
			printf("--------------------- Basketball ----------------------\n");
			break;
		default:
			printf("Enter valid number\n");			
			return;			
	}
	
	printf("Enter Team Name [As entered earlier] :\n");
	while (getchar() != '\n'); // for 1st one
	fgets(teamName, sizeof(teamName), stdin);
	teamName[strcspn(teamName, "\n")] = '\0'; // remove newline
	
	if (sportNo == 1) {
		fd = fopen("volleyball.txt", "r");
	} else if (sportNo == 2) {
		fd = fopen("kabaddi.txt", "r");
	} else if (sportNo == 3) {
		fd = fopen("basketball.txt", "r");
	}
	
	if (fd == NULL) {
		printf("open failed\n");
		return;
	}
	
	int found = 0, teamFound = 0, age, num;
	char name[50], line[200], year[20];
	printf("Enter the full name of player you want to search : ");
	fgets(name, sizeof(name), stdin);
	name[strcspn(name, "\n")] = '\0'; // remove newline
	
	while (found != 1 && fgets(line, sizeof(line), fd)) {
		if (teamFound == 0 && strstr(line, "Team Name :") != NULL && strstr(line, teamName) != NULL)
			teamFound = 1;
		if (teamFound == 1 && strstr(line, "*************************") != NULL)
			break;	
		if (teamFound == 1 && strstr(line, "Name :") != NULL) {	
			if (strstr(line, name) != NULL) {
				found = 1;
				break;
			}	
		}
	}
	
	if (found == 1) {
		printf("Player found\n");
	} else if (found == 0) {
		printf("Player not found\n");
	}
	
	fclose(fd);
	
	printf("\nDo you want to continue? (1 = yes, 0 = no) : ");
	int x;
	scanf("%d", &x);
	printf("\n");
	if (x == 1) {
		selectMenu();
	} else if (x == 0) {
		return;
	}
}

//Make slot Menu

#define MAXTEAMS 100
#define MAXMATCHES 200

struct teamNode {
	char name[30];
	int matchID;
	struct teamNode *left;
	struct teamNode *right;
};
typedef struct teamNode teamNode;

teamNode *createLeaf(char *teamName) {
	teamNode *ptr = (teamNode *) malloc (sizeof(teamNode));
	strcpy(ptr->name, teamName);
	ptr->matchID = 0;          //Leaf Nodes are teams only(not related to matches)
	ptr->left = NULL;
	ptr->right = NULL;
	return ptr;
}

teamNode *createInternal(teamNode *first, teamNode *second, int id) {
	teamNode *ptr = (teamNode *) malloc (sizeof(teamNode));
	sprintf(ptr->name, "Winner of M%d", id);
	ptr->matchID = id;         //Internal Nodes have ID's(This are teams which still not decided)   
	ptr->left = first;
	ptr->right = second;
	return ptr;
}

void freeTree(teamNode *root) {
	if (root == NULL)
		return;
	freeTree(root->left);
	freeTree(root->right);
	free(root);
}

void makeSlots() {
	int sportNo;
	FILE *fd;
	
	printf("Select the sport by choosing corresponding number :\n");
	printf("1 - Volleyball\n2 - Kabbadi\n3 - Basketball\n");
	printf("Select the number : ");
	scanf("%d", &sportNo);
	switch (sportNo) {
		case 1:
			printf("--------------------- Volleyball ---------------------\n");
			break;
		case 2:
			printf("---------------------- Kabbadi ------------------------\n");
			break;
		case 3:
			printf("--------------------- Basketball ----------------------\n");
			break;
		default:
			printf("Enter valid number\n");			
			return;			
	}
	
	if (sportNo == 1) {
		fd = fopen("volleyball.txt", "r");
	} else if (sportNo == 2) {
		fd = fopen("kabaddi.txt", "r");
	} else if (sportNo == 3) {
		fd = fopen("basketball.txt", "r");
	}
	
	if (fd == NULL) {
		printf("open failed\n");
		return;
	}
	
	char line[200];
	char *teams[MAXTEAMS];
	int numofTeams = 0;
	
	while (fgets(line, sizeof(line), fd) != NULL) {
		if (numofTeams < MAXTEAMS && strstr(line, "Team Name :") != NULL) {
			teams[numofTeams] = (char *) malloc (30 * sizeof(char));
			sscanf(line, "Team Name : %[^\n]", teams[numofTeams]);
			numofTeams++;
		}
	}
	
	if (numofTeams < 2) {
		printf("Not enough teams to create slots\n");
		return;
	}
	
	printf("Total teams : %d\n", numofTeams);
	printf("Teams are as follows :\n");
	for (int j = 0; j < numofTeams; j++)
		printf("%s\n", teams[j]);
	
	/*1st we have to find number of preliminary matches and
	  according to that we have to select teams and remaining
	  will get byes and they will be in next round directly*/
	/*We are doing this bcoz we have to balance the in power of two*/
	/*We use following terms-
	  #p = closest power of 2 to number of teams
	  #num of prelim = num of teams - p
	  #num of prelim teams = 2 * num of prelim matches*/
	
	int p = 1;	//closest power of 2 to number of teams
	while (p * 2 <= numofTeams)
		p = p * 2;
	
	int prelimMatches = numofTeams - p;
	int prelimTeams = 2 * prelimMatches;
	
	/*We mainly use three arrays to handle matches -
	  #teamNode *curr [stores the teams/matches at the same level of trees]
	  #teamNode *next [stores the teams/matches at upper level of curr level]
	  #teamNode *matches [stores matches orderwise]*/
	  
	teamNode *curr[MAXTEAMS];
	int currSize = 0;
	
	teamNode *matches[MAXMATCHES];
	for (int i = 0; i < MAXMATCHES; i++)
		matches[i] = NULL;
	
	int matchID = 1;	//corresponds to matchID
	int idx = 0;	//corresponds to array of teams
	
	//For preliminary matches
	for (int i = 0; i < prelimMatches; i++) {
		teamNode *left = createLeaf(teams[idx++]);
		teamNode *right = createLeaf(teams[idx++]);
		
		teamNode *parent = createInternal(left, right, matchID); //winner of above leaf teams
		matches[matchID] = parent;	//stored matches according to index
		curr[currSize++] = parent;	//storing current level
		matchID++;
	}
	
	//For bye teams
	while (idx < numofTeams)
		curr[currSize++] = createLeaf(teams[idx++]);
	
	//Till now all the teams from teams array have come to its base position
	
	//Building rest of tree
	while (currSize > 1) {	//currSize reffers to number of teams/matches at current level
		teamNode *next[MAXTEAMS]; //teams or matches at the upper level of current level
		int nextSize = 0;
		for (int i = 0; i < currSize; i = i + 2) {	//i = i + 2 bcoz we are dealing two teams at a time
			if (i + 1 < currSize) {
				teamNode *parent = createInternal(curr[i], curr[i+1], matchID);
				matches[matchID] = parent;
				next[nextSize++] = parent;
				matchID++;
			} else {
				next[nextSize++] = curr[i];
			}
		}
		currSize = nextSize;
		for (int k = 0; k < nextSize; k++)		//making next level of tree
			curr[k] = next[k];
	}
	
	int numofMatches = matchID - 1;
	
	//Printing the slots
	printf("Match slots are as follws ->\n");
	for (int i = 1; i <= numofMatches; i++) {
		teamNode *matchNode = matches[i];
		printf("M%d: %s VS %s\n", i, matchNode->left->name, matchNode->right->name);
	}
	printf("\nFinal match is M%d\n", numofMatches);
	
	freeTree(curr[0]);		//sending root node to make it free
}

//Menu select function
void selectMenu() {
	int n;
	printf("Select the options :\n");
	printf("1 - Add teams\n");
	printf("2 - Add player in team\n");
	printf("3 - Search player\n");
	printf("4 - Make slots\n");
	printf("Enter option : ");
	scanf("%d", &n);
	switch (n) {
		case 1:
			addTeam();
			break;
		case 2:
			addPlayer();
			break;
		case 3:
			searchPlayer();
			break;
		case 4:
			makeSlots();
			break;
		default:
			printf("Invalid option\n");
			return;		
	}
}

//Main function
int main() {
	selectMenu();
	return 0;
}
