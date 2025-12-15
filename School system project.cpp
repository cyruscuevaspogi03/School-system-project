#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ACCOUNTS 150
#define MAX_NAME 60
#define MAX_USER 32
#define MAX_PASS 32
#define MAX_PROGRAM 16
#define MAX_CLASSES 40
#define MAX_CLASS_NAME 80

typedef enum { ROLE_STUDENT, ROLE_TEACHER, ROLE_REGISTRAR, ROLE_ADMIN } Role;

typedef struct {
	char username[MAX_USER];
	char password[MAX_PASS];
	char fullname[MAX_NAME];
	Role role;
	char program[MAX_PROGRAM]; /* only for students */
	int logged_in;
	char classes[MAX_CLASSES][MAX_CLASS_NAME];
	int class_count;
	int time_in;
} Account;

/* Global storage */
Account accounts[MAX_ACCOUNTS];
int account_count = 0;

/* Function Prototypes */
void clearScreen();
void pause_wait();
void seed_demo();
void main_menu();
void create_account();
void login();
int find_account(const char *username);
void forgot_password();
void about_school();

/* Role menus */
void student_menu(int idx);
void teacher_menu(int idx);
void registrar_menu(int idx);
void admin_menu(int idx);

/* Student functions */
void student_profile(int idx);
void student_view_schedule(int idx);
void student_enroll(int idx);
void student_request_certificate(int idx);

/* Teacher functions */
void teacher_time(int idx);
void teacher_attendance(int idx);
void college_teacher_schedule(int idx);
void teacher_class_record(int idx);

/* Registrar functions */
void registrar_time(int idx);
void registrar_view_students();

/* Admin functions */
void admin_time(int idx);
void admin_list_accounts();
void admin_manage_faculty();

/* ---------------- IMPLEMENTATION ---------------- */

void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}


void pause_wait() {
	printf("\nPress Enter to continue...");
	getchar();
}

int main(void) {
	seed_demo();
	main_menu();
	return 0;
}

void seed_demo() {
	/* admin */
	strcpy(accounts[0].username, "admin");
	strcpy(accounts[0].password, "admin");
	strcpy(accounts[0].fullname, "System Admin");
	accounts[0].role = ROLE_ADMIN;
	account_count++;

	/* registrar */
	strcpy(accounts[1].username, "registrar");
	strcpy(accounts[1].password, "regis");
	strcpy(accounts[1].fullname, "School Registrar");
	accounts[1].role = ROLE_REGISTRAR;
	account_count++;

	/* teacher */
	strcpy(accounts[2].username, "teacher");
	strcpy(accounts[2].password, "teacher");
	strcpy(accounts[2].fullname, "COLLEGE TEACHER");
	accounts[2].role = ROLE_TEACHER;
	account_count++;

	/* student (BSCS) */
	strcpy(accounts[3].username, "bscs1");
	strcpy(accounts[3].password, "bscs1m1");
	strcpy(accounts[3].fullname, "BSCS Student");
	accounts[3].role = ROLE_STUDENT;
	strcpy(accounts[3].program, "BSCS");
	accounts[3].class_count = 0;
	account_count++;
	
	/* student (BSCS Second) */
	strcpy(accounts[4].username, "bscs2");
	strcpy(accounts[4].password, "bscs2n1");
	strcpy(accounts[4].fullname, "BSCS Second Student");
	accounts[4].role = ROLE_STUDENT;
	strcpy(accounts[4].program, "BSCS");
	accounts[4].class_count = 0;
	account_count++;
	
	/* student (BSCS Third) */
	strcpy(accounts[5].username, "bscs3");
	strcpy(accounts[5].password, "bscs3m1");
	strcpy(accounts[5].fullname, "BSCS Third Student");
	accounts[5].role = ROLE_STUDENT;
	strcpy(accounts[5].program, "BSCS");	
	accounts[5].class_count = 0;
	account_count++;
	
	/* student (BSCS Fourth) */
	strcpy(accounts[6].username, "bscs4");
	strcpy(accounts[6].password, "bscs4n1");
	strcpy(accounts[6].fullname, "BSCS Fourth Student");
	accounts[6].role = ROLE_STUDENT;
	strcpy(accounts[6].program, "BSCS");
	accounts[6].class_count = 0;
	account_count++;
	
	/* example BSOA First student */
	strcpy(accounts[7].username, "bsoa1");
	strcpy(accounts[7].password, "bsoa");
	strcpy(accounts[7].fullname, "BSOA First Student");
	accounts[7].role = ROLE_STUDENT;
	strcpy(accounts[7].program, "BSOA");
	accounts[7].class_count = 0;
	account_count++;
	
	/* example BSOA Second student */
	strcpy(accounts[8].username, "bsoa2");
	strcpy(accounts[8].password, "bsoa2n1");
	strcpy(accounts[8].fullname, "BSOA Second Student");
	accounts[8].role = ROLE_STUDENT;
	strcpy(accounts[8].program, "BSOA");
	accounts[8].class_count = 0;
	account_count++;
	
	/* example BSOA Third student */
	strcpy(accounts[9].username, "bsoa3");
	strcpy(accounts[9].password, "bsoa3m1");
	strcpy(accounts[9].fullname, "BSOA Third Student");
	accounts[9].role = ROLE_STUDENT;
	strcpy(accounts[9].program, "BSOA");
	accounts[9].class_count = 0;
	account_count++;
	
	/* example BSOA Fourth student */
	strcpy(accounts[10].username, "bsoa4");
	strcpy(accounts[10].password, "bsoa4n1");
	strcpy(accounts[10].fullname, "BSOA Fourth Student");
	accounts[10].role = ROLE_STUDENT;
	strcpy(accounts[10].program, "BSOA");
	accounts[10].class_count = 0;
	account_count++;

	/* example BTVTED First student */
	strcpy(accounts[11].username, "btvted1");
	strcpy(accounts[11].password, "btvted");
	strcpy(accounts[11].fullname, "BTVTED First Student");
	accounts[11].role = ROLE_STUDENT;
	strcpy(accounts[11].program, "BTVTED");
	accounts[11].class_count = 0;
	account_count++;
	
	/* examlpe BTVTED Second student */
	strcpy(accounts[12].username, "btvted2");
	strcpy(accounts[12].password, "btvted2n1");
	strcpy(accounts[12].fullname, "BTVTED Second student");
	accounts[12].role = ROLE_STUDENT;
	strcpy(accounts[12].program, "BTVTED");
	accounts[12].class_count = 0;
	account_count++;
	
	/* example BTVTED Third student */
	strcpy(accounts[13].username, "btvted3");
	strcpy(accounts[13].password, "btvted3m1");
	strcpy(accounts[13].fullname, "BTVTED Third student");
	accounts[13].role = ROLE_STUDENT;
	strcpy(accounts[13].program, "BTVTED");
	accounts[13].class_count = 0;
	account_count++;
	
	/* example BTVTED Fourth student */
	strcpy(accounts[14].username, "btvted4");
	strcpy(accounts[14].password, "btvted4m1");
	strcpy(accounts[14].fullname, "BTVTED Second student");
	accounts[14].role = ROLE_STUDENT;
	strcpy(accounts[14].program, "BTVTED");
	accounts[14].class_count = 0;
	account_count++;
}

void main_menu() {
	int running = 1;
	while (running) {
		clearScreen();
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |______________________  SCHOOL MANAGEMENT SYSTEM  ___________________________|\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |                   1) Login                                                  |\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |                   2) Create account                                         |\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |                   3) Forgot password                                        |\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |                   4) About                                                  |\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               |                   5) Exit                                                   |\n");
		printf("                               |+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("                               | Choose: ");
		int opt = 0;
		if (scanf("%d", &opt) != 1) {
			while(getchar()!='\n');
			opt = 0;
		}
		while(getchar()!='\n');
		switch(opt) {
			case 1:
				login();
				break;
			case 2:
				create_account();
				break;
			case 3:
				forgot_password();
				break;
			case 4:
				about_school();
				break;
			case 5:
				running = 0;
				break;
			default:
				printf("Invalid choice.\n");
				break;
		}
		if (running) pause_wait();
	}
	printf("\nExiting... Goodbye Baby ko!\n");
}

int find_account(const char *username) {
	for (int i = 0; i < account_count; ++i)
		if (strcmp(accounts[i].username, username) == 0)
			return i;
	return -1;
}

void create_account() {
	clearScreen();
	if (account_count >= MAX_ACCOUNTS) {
		printf("Account limit reached.\n");
		return;
	}

	Account a;
	memset(&a, 0, sizeof(Account));
	printf("|_____ CREATE ACCOUNT _______\n");
	printf("| Username: ");
	scanf("%31s", a.username);
	while(getchar()!='\n');

	if (find_account(a.username) != -1) {
		printf("Username already exists!\n");
		return;
	}

	printf("| Full name: ");
	fgets(a.fullname, MAX_NAME, stdin);
	if (a.fullname[strlen(a.fullname)-1]=='\n') a.fullname[strlen(a.fullname)-1]='\0';

	printf("| Password: ");
	scanf("%31s", a.password);
	while(getchar()!='\n');
	
	
	printf("               |_____________________________________________|\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |         Please Select Your Role Please      |\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |            1). Student                      |\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |            2). Teacher                      |\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |            3). Registrar                    |\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |            4). Admin                        |\n");
	printf("               |+++++++++++++++++++++++++++++++++++++++++++++|\n");
	printf("               |_____________________________________________|\n");
	printf("               | Choose : ");
	int r;
	scanf("%d", &r);
	while(getchar()!='\n');
	if (r < 1 || r > 4) {
		printf("Invalid role.\n");
		return;
	}

	a.role = (Role)(r-1);
	a.class_count = 0;
	a.time_in = 0;

	if (a.role == ROLE_STUDENT) {
		printf("Program (BSCS/BSOA/BTVTED): ");
		scanf("%15s", a.program);
		while(getchar()!='\n');
	}

	accounts[account_count++] = a;
	printf("Account successfully created for %s!\n", a.fullname);
}

void login() {
	clearScreen();
	char uname[MAX_USER], pass[MAX_PASS];
	printf("+++++++++++++ LOGIN ++++++++++++++|\n");
	printf("| Username:  ");
	scanf("%31s", uname);
	printf("| Password:  ");
	scanf("%31s", pass);
	while(getchar()!='\n');

	int idx = find_account(uname);
	if (idx == -1) {
		printf("Account not found!\n");
		return;
	}
	if (strcmp(accounts[idx].password, pass) != 0) {
		printf("Incorrect password.\n");
		return;
	}

	clearScreen();
	printf("Welcome, %s!\n", accounts[idx].fullname);

	switch(accounts[idx].role) {
		case ROLE_STUDENT:
			student_menu(idx);
			break;
		case ROLE_TEACHER:
			teacher_menu(idx);
			break;
		case ROLE_REGISTRAR:
			registrar_menu(idx);
			break;
		case ROLE_ADMIN:
			admin_menu(idx);
			break;
		default:
			printf("Unknown role.\n");
			break;
	}
}

void forgot_password() {
	clearScreen();
	char uname[MAX_USER];
	printf("--- FORGOT PASSWORD ---\n");
	printf("Enter username: ");
	scanf("%31s", uname);
	while(getchar()!='\n');

	int idx = find_account(uname);
	if (idx == -1) {
		printf("Username not found.\n");
		return;
	}

	printf("Enter new password: ");
	scanf("%31s", accounts[idx].password);
	while(getchar()!='\n');
	printf("Password updated successfully!\n");
}

void about_school() {
	clearScreen();
	printf("--- ABOUT SCHOOL ---\n");
	printf("Mission: Philippine Technological Institute of Science, Arts and Trade, Inc. (PHILTECH) is dedicated to give quality education to the development of every Filipino. It aims to Hone Students who are values oriented and phiysically, socially, academically, socially and spiritually committed to the achievement of life-long learning and service to the nation.\n");
	printf("Vision: PHILTECH shall emerge as one of the educational institutions in the Philippines that can provide academic, appropriate techonology and prduce graduates who are globally competetive and shall serve as pillar in this challenging world.\n");
}

/* ---------------- STUDENT ---------------- */

void student_menu(int idx) {
	int run = 1;
	while (run) {
		clearScreen();
		printf("        |++++++++++++++++++++++++++++++++++++++|");
		printf("        |           STUDENT MENU (%s)          |\n", accounts[idx].fullname);
		printf("        |______________________________________|\n");
		printf("        |       1) Profile                     |\n");
		printf("        |++++++++++++++++++++++++++++++++++++++|\n");
		printf("        |       2) View Schedule               |\n");
		printf("        |++++++++++++++++++++++++++++++++++++++|\n");
		printf("        |       3) Enroll Class                |\n");
		printf("        |++++++++++++++++++++++++++++++++++++++|\n");
		printf("        |       4) Request Certificate         |\n");
		printf("        |++++++++++++++++++++++++++++++++++++++|\n");
		printf("        |       5) Sign Out                    |\n");
		printf("        |++++++++++++++++++++++++++++++++++++++|\n");
		printf("        | Choose: ");
		int opt;
		scanf("%d", &opt);
		while(getchar()!='\n');
		switch(opt) {
			case 1:
				student_profile(idx);
				break;
			case 2:
				student_view_schedule(idx);
				break;
			case 3:
				student_enroll(idx);
				break;
			case 4:
				student_request_certificate(idx);
				break;
			case 5:
				run = 0;
				break;
			default:
				printf("Invalid choice.\n");
				break;
		}
		if (run) pause_wait();
	}
}

void student_profile(int idx) {
	clearScreen();
	printf("--- PROFILE ---\n");
	printf("Name: %s\nUsername: %s\nProgram: %s\n", accounts[idx].fullname, accounts[idx].username, accounts[idx].program);
	printf("Change password? (y/n): ");
	char ch = getchar();
	while(getchar()!='\n');
	if (tolower(ch)=='y') {
		char newpass[MAX_PASS];
		printf("New password: ");
		scanf("%31s", newpass);
		while(getchar()!='\n');
		strcpy(accounts[idx].password, newpass);
		printf("Password changed.\n");
	}
}

/* ------------------ SCHEDULES (BSOA / BSCS / BTVTED) ------------------ */

void student_view_schedule(int idx) {
	clearScreen();
	printf("--- WEEKLY CLASS SCHEDULE ---\n\n");

	if (strcmp(accounts[idx].program, "BSOA") == 0 || strcmp(accounts[idx].program, "BSOA1M1") == 0) {
		
		printf("PROGRAM: BSOA 1st Year - Bachelor of Science in Office Administration\n\n");
		printf("|++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| TIME         | MON                | TUE                  | WED                | THU                | FRI                | SAT                |\n");
		printf("|++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("|  7:00 - 8:00 |                    |                      |                    |                    |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  8:00 - 8:45 |                    |                      |                    |                    |                    | NSTP1 404 MAIN     |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  8:45 - 9:00 |                                   B R E A K T I M E            |                    |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  9:00 - 10:00|                    |                      |                    |                    |                    | NSTP1 404 MAIN     |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:00 - 10:45|                    |                      |                    |                    |                    | NSTP1 404 MAIN     |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:45 - 11:15|                                   L U N C H   B R E A K        |                    |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 11:15 - 12:00|                    | GE104 403 MAIN       |                    |                    |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 12:00 - 1:00 |                    |                      |                    |                    |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  1:00 - 2:00 | GE104 104-ANNEX    | OACC102 LEC 411-MAIN |                    | GE2 408-MAIN       |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  2:00 - 2:45 |                    | OACC102 LEC 411-MAIN |                    | GE2 408 MAIN       |                    | GE 101 404 MAIN    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  2:45 - 3:00 |                                   B R E A K T I M E                                                                           |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  3:00 - 4:00 |                    | OACC102 LAB CL2-MAIN |                    | GE2 408-MAIN       |                    | GE 101 404 MAIN    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  4:00 - 4:45 | OACC101 102-ANNEX  | OACC102 LAB CL2-MAIN |                    | PATHFIT1 408-MAIN  |                    | GE 101 404 MAIN    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  4:45 - 5:15 |                                   B R E A K T I M E                                                                           |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  5:15 - 6:00 | OACC101 102-ANNEX  | OACC102 LAB CL2-MAIN |                    | PATHFIT1 408-MAIN  |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  6:00 - 7:00 |                    | OACC102 LAB CL2-MAIN |                    | PLS 408 MAIN       |                    |                    |\n");
		printf("|----------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| \nSUBJECTS CORE | SUBJECT DESCRIP:\n");
		printf("| GE101          - Understanding the Self                      | Mr. Vele\n");
		printf("| GE104          - Readings in Philippine History              | Mr. Lacerna\n");
		printf("| GE2            - Mathematics in the Modern World             | Ms. Igharas\n");
		printf("| OACC101        - Foundations of Shorthand                    | Ms. Octavo\n");
		printf("| OACC102        - Keyboarding and Documents Processing        | Ms. Rendora\n");
		printf("| PATHFIT1       - Movement Competency Training                | Ms. Rendora\n");
		printf("| PLS            - PhilTech Life and Spirit                    | Mr. Atienza\n");
		printf("| NSTP1          - National Service Training Program I (CWTS)  | Mr. Atienza\n");
	}
	
	if (strcmp(accounts[idx].program, "BSOA") == 0) {
		
		printf("PROGRAM: BSOA 2nd Year - Bachelor of Science in Office Administration\n\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| TIME         | MON                | TUE                  | WED                | THU                | FRI                | SAT               |\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| 7:00 - 8:00  |                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:00 - 8:45  |                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:45 - 9:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 9:00 - 10:00 |                    |  OACC 205 402 - MAIN |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:00 - 10:45|                    |  OACC 205 402 - MAIN |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:45 - 11:15|                                 L U N C H   B R E A K                                                                        |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 11:15 - 12:00|                    |  OACC 205 402 - MAIN |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 12:00 - 1:00 |                    |     GE 403 - MAIN    |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 1:00 - 2:00  |                    |     GE 403 - MAIN    |                    |                   |  CBME1 403 - MAIN  |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:00 - 2:45  |                    |     GE 403 - MAIN    | OACC104 403 - MAIN |                   |  CBME1 403 - MAIN  |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:45 - 3:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 3:00 - 4:00  |                    |                      | OACC104 403 - MAIN |                   |  CBME1 403 - MAIN  |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:00 - 4:45  |                    |                      | OACC104 403 - MAIN |                   |    GE6 403 - MAIN  |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:45 - 5:15  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 5:15 - 6:00  |                    |  PATHFIT 405 - MAIN  |  VAL 403 - MAIN    |                   |    GE6 403 - MAIN  |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 6:00 - 7:00  |                    |  PATHFIT 405 - MAIN  |  VAL 403 - MAIN    |                   |    GE6 403 - MAIN  |                    |\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| \nSUBJECTCODE | SUBJECT DESCRIP:                                     |\n");
		printf("| GE 5          - Purposive Communication                              | Mr. LACERNA\n");
		printf("| GE 6          - ART APPRECIATION                                     | Ms. RENDORA\n");
		printf("| VAL           - VALUES FORMATION                                     | Ms.   VELE\n");
		printf("| CMBE 1        - OPERATION MANAGEMENT (TQM)                           | Mr. CALCENA\n");
		printf("| OACC 205      - CUSTOMER REKATIONS                                   | Ms. CARMONA\n");
		printf("| OACC 104      - ADVANCED SHORTHAND                                   | Ms. IGHARAS\n");
		printf("| PATHIFIT 3    - Movement Competency Training                         | Ms. RENDORA\n");
	}
	
	if (strcmp(accounts[idx].program, "BSOA") == 0) {
		
		printf("PROGRAM: BSOA 3rd Year - Bachelor of Science in Office Administration\n\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| 7:00-8:00    |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");   
	    printf("| 8:45-9:00    |                                        B R E A K  T I M E                                               |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10;00-10:45  |                    |                      |                    |                   | ELEC1 402 MAIN     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                        L U N C H  B R E A K                                                                  |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 11:15-12:00  | ELEC2 CL2 MAIN     |                      |                    |                   | ELEC1 402 MAIN     | QACC311 406 MAIN   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 12:00-1:00   | ELEC2 CL2 MAIN     |                      |                    |                   |                    | QACC311 406 MAIN   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    | ELEC2 CL2 MAIN     | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 2:45-3:00    |                                        B R E A K  T I M E                                                                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 3:00-4:00    | ELEC2 CL2 MAIN     | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n"); 
        printf("| 4:00-4:45    | ELEC2 LEC 403 MAIN | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 4:45-5:15    |                                        B R E A K  T I M E                                                                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");;
        printf("| 5:15-6:00    |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 6:00-7:00    |                    |                      |                    |                   |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| GE8       - Rizal's Life and Works                       |\n");
	    printf("| OACC311   - Internet Research for Business               |\n");
      	printf("| OACC312   - Machine Shorthand                            |\n");
	    printf("| ELEC1     - Costumer Analytics                           |\n");
	    printf("| ELEC2     - Web Design                                   |\n");
	}
	
	if (strcmp(accounts[idx].program, "BSOA") == 0) {
		
		printf("PROGRAM: BSOA 3rd Year - Bachelor of Science in Office Administration\n\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| 7:00-8:00    |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");   
	    printf("| 8:45-9:00    |                                        B R E A K  T I M E                                               |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      |                    |                   |                    | GE8 405 MAIN       |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10;00-10:45  |                    |                      |                    |                   | ELEC1 402 MAIN     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                        L U N C H  B R E A K                                                                  |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 11:15-12:00  | ELEC2 CL2 MAIN     |                      |                    |                   | ELEC1 402 MAIN     | QACC311 406 MAIN   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 12:00-1:00   | ELEC2 CL2 MAIN     |                      |                    |                   |                    | QACC311 406 MAIN   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    | ELEC2 CL2 MAIN     | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 2:45-3:00    |                                        B R E A K  T I M E                                                                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 3:00-4:00    | ELEC2 CL2 MAIN     | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n"); 
        printf("| 4:00-4:45    | ELEC2 LEC 403 MAIN | QACC312 405 MAIN     |                    |                   | QACC312 402 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 4:45-5:15    |                                        B R E A K  T I M E                                                                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");;
        printf("| 5:15-6:00    |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 6:00-7:00    |                    |                      |                    |                   |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| GE8       - Rizal's Life and Works                       |\n");
	    printf("| OACC311   - Internet Research for Business               |\n");
      	printf("| OACC312   - Machine Shorthand                            |\n");
	    printf("| ELEC1     - Costumer Analytics                           |\n");
	    printf("| ELEC2     - Web Design                                   |\n");
	}
	
	if (strcmp(accounts[idx].program, "BSOA") == 0) {
		
		printf("PROGRAM: BSOA 4th Year - Bachelor of Science in Office Administration\n\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| 7:00-8:00    |                    |                      |                    |                   | ELEC5 404 MAIN     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   | ELEC5 404 MAIN     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");   
	    printf("| 8:45-9:00    |                                        B R E A K  T I M E                                                                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      |                    |                   | ELEC5 404 MAIN     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");        
        printf("| 10;00-10:45  |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                        L U N C H  B R E A K                                                                  |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 11:15-12:00  |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 12:00-1:00   |                    |                      |                    |                   |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    |                      |                    |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    |                    |                      | CBME2 404 MAIN     |                   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 2:45-3:00    |                                         B R E A K  T I M E                                                                   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
     	printf("| 3:00-4:00    |                    |                      | CBME2 404 MAIN     | ELEC4 403 MAIN    |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 4:00-4:45    |                    |                      | CBME2 404 MAIN     | OACC415 403 MAIN  |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 4:45-5:15    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 5:15-6:00    |                    |                      | ELEC4 404 MAIN     | OACC415 403 MAIN  |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 6:00-7:00    |                    |                      | ELEC4 404 MAIN     | OACC415 403 MAIN  |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| CBME2     - Strategic Management                         |\n");
	    printf("| OACC415   - Taxation                                     |\n");
      	printf("| ELEC4     - Introduction to Project Management           |\n");
	    printf("| ELEC5     - Accounting 2                                 |\n");
	}

    if (strcmp(accounts[idx].program, "BSCS") == 0) {
    	
		printf("PROGRAM: BSCS - Bachelor of Science in Computer Science\n\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| 7:00 - 8:00  |                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:00 - 8:45  |                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:45 - 9:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 9:00 - 10:00 |                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:00 - 10:45|                    |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:45 - 11:15|                                 L U N C H   B R E A K                                                                        |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 11:15 - 12:00| CC111 LEC 405 MAIN |                      |                    |                   | CC112 LEC 405 MAIN | GE111 - 406 MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 12:00 - 1:00 | CC112 CL1 MAIN     |                      |                    |                   | CC111 LEC 405 MAIN | GE111 - 406 MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 1:00 - 2:00  |                    | GE112 - 405 MAIN     |                    |                   | GE113 405 MAIN     | NSTP1 - 406 MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:00 - 2:45  | CC112 CL1 MAIN     |                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:45 - 3:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 3:00 - 4:00  |                    | GE112 - 405 MAIN     |                    |                   | CC111 LAB 406 MAIN | NSTP1 - 406 MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:00 - 4:45  | PLS 105 - ANNEX    | GE112 - 405 MAIN     |                    |                   | CC111 LAB 406 MAIN | NSTP1 - 406 MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:45 - 5:15  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 5:15 - 6:00  | GE113 105 - ANNEX  | PATHFIT 1 - 405 MAIN |                    |                   | CC111 LAB 406 MAIN |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 6:00 - 7:00  | GE113 105 - ANEX   | PATHFIT 1 - 405 MAIN |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| \nSUBJECTCODE | SUBJECT DESCRIP:                                     |\n");
		printf("| GE 111       - Understanding the self                               | Mr. Vele\n");
		printf("| GE 112       - Mathematics In the World                             | Mr. Rodrigues\n");
		printf("| CC 111       - Introduction To Computing With Productivity tools    | Mr. Jimenez\n");
		printf("| CC 112       - Fundamentals of Programming 1                        | Mr. Jimenez\n");
		printf("| PLS 1        - PHILTECH life and Spirit                             | Ms. Rendora\n");
		printf("| GE 113       - Readings in the Philippine History                   | Mr. Lancerna\n");
		printf("| PATHFIT 1    - Movement Competency Training                         | Ms. Rendora\n");
		printf("| NSTP 1       - National Service Training Program 1 (CWTS)           | Mr. Atenza\n");
	}
	
	if (strcmp(accounts[idx].program, "BSCS") == 0) {
		
		printf("PROGRAM: BSCS 2nd Year - Bachelor of Science in Computer Science\n\n");
        printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");  
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| 7:00-8:00    |                    |                      |                    |                   | GAB211 LAB CL1 MAIN|                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   | GAB211 LAB CL1-MAIN|                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:45-9:00    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      |                    |                   | GAB211 LAB CL1 MAIN|                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10;00-10:45  |                    |                      |                    |                   | CC214 LEC 404 MAIN |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                         L U N C H   B R E A K                                                                |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 11:15-12:00  |                    | CC214 LEC 405 MAIN   | GE116 404 MAIN     |                   | GE116 MAIN 404     |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
       	printf("| 12:00-1:00   |                    | CC214 LAB CL1 MAIN   |                    |                   | GE116 MAIN 404     |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    | CC214 LAB CL1 MAIN   | GE228 406 MAIN     | GAD211 404 MAIN   |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    |                    | CC214 LAB CL1 MAIN   | GE228 406 MAIN     | GAD211 404 MAIN   | CC225 LAB CL1 MAIN |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 2:45-3:00    |                                         B R E A K  T I M E                                                                   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 3:00-4:00    |                    | PATHFIT3 411 MAIN    | GE228 406 MAIN     | DS121 404 MAIN    | CC25 LAB CL1 MAIN  |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 4:00-4:45    |                    | PATHFIT3 411 MAIN    | GEE1 405 MAIN      | DS121 404 MAIN    | CC25 LAB CL1 MAIN  |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 4:45-5:15    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 5:15-6:00    |                    | CC225 L3C 411 MAIN   | GEE1 405 MAIN      | DS121 404 MAIN    |                    |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 6:00-7:00    |                    | CC225 L3C 411 MAIN   | GEE1 405 MAIN      |                   |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| DS121     - Discrete Structure 1                         |\n");
	    printf("| GE116     - Purposive Communication                      |\n");
     	printf("| GE228     - The Contemporary World                       |\n");
	    printf("| GEE1      - Gender and Society                           |\n");
    	printf("| CC214     - Data Structures and Algorithms               |\n");
	    printf("| GAD211    - Game Art Development                         |\n");
	    printf("| PATHFIT3  - Individual/Dual Sports                       |\n");
	    printf("| CC225     - Information Management                       |\n");
	}
	
	if (strcmp(accounts[idx].program, "BSCS") == 0) {
		
		printf("PROGRAM: BSCS 3rd Year - Bachelor of Science in Computer Science\n\n");
        printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");  
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| 7:00-8:00    |                    |                      |                    |                   | SP321 403 MAIN     | IAS311 CL1 MAIN    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   | SP321 403 MAIN     | IAS311 CL1 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:45-9:00    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      | CC316 LEC CL1 MAIN |                   | SP321 403 MAIN     | IAS311 CL1 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10;00-10:45  |                    |                      | CC316 LEC CL1 MAIN |                   | CC316 CL1 MAIN     | SE321 CL1 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                        L U N C H   B R E A K                                                                 |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");;
	    printf("| 11:15-12:00  |                    |                      | ELEC311 CL2 MAIN   |                   | CC316 CL1 MAIN     | SE321 CL1 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 12:00-1:00   |                    |                      | ELEC311 CL2 MAIN   |                   | CC316 CL1 MAIN     | SE321 CL1 MAIN     |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    |                      | ELEC311 CL2 MAIN   |                   |                    | SE321 CL1 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    |                    |                      |                    |                   |                    | AL312 CL2 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 2:45-3:00    |                                         B R E A K  T I M E                                                                   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 3:00-4:00    |                    |                      |                    |                   |                    | AL312 CL2 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");  
        printf("| 4:00-4:45    |                    |                      |                    |                   |                    | AL312 CL2 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 4:45-5:15    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 5:15-6:00    |                    |                      |                    |                   |                     |                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 6:00-7:00    |                    |                      |                    |                   |                     |                   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| SE321     - Software Engineering 1                       |\n");
	    printf("| AL312     - Automata Theory and Formal Languages         |\n");
	    printf("| SP321     - Social Issues and Professional Practice 1    |\n");
	    printf("| CC316     - Application Dev't and Emerging Technologies  |\n");
	    printf("| IAS311    - Information Assurance and Security           |\n");
	    printf("| ELEC311   - Intelligent System (Elective 1)              |\n");
	}
	
	if (strcmp(accounts[idx].program, "BSCS") == 0) {
		
		printf("PROGRAM: BSCS 4th Year - Bachelor of Science in Computer Science\n\n");
        printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
	    printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");  
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| 7:00-8:00    |                    |                      |                    |                   | ELEC413 411 MAIN   |                    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:00-8:45    |                    |                      |                    |                   | ELEC 413 411 MAIN  | THS422 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 8:45-9:00    |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 9:00-10:00   |                    |                      |                    |                   | ELEC413 411 MAIN   | THS422 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10;00-10:45  |                    |                      |                    |                   | NC421 LEC 411 MAIN | THS422 CL2MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 10:45-11:15  |                                         L U N C H  B R E A K                                                                 |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 11:15-12:00  |                    |                      |                    |                   | NC421 LEC 411 MAIN | OS411 CL2 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("| 12:00-1:00   |                    |                      |                    |                   |                    | OS411 CL2 MAIN     |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 1:00-2:00    |                    |                      | AS22 411 MAIN      |                   |                    | OS411 CL2 MAIN     |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("| 2:00-2:45    |                    |                      | AS22 411 MAIN      |                   |                    | SAP421 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("|  2:45-3:00   |                                         B R E A K  T I M E                                                                   |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|  3:00-4:00   |                    |                      | AS22 411 MAIN      |                   |                    | SAP421 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("|  4:00-4:45   |                    |                      | NC421 LAB CL1 MAIN |                   |                    | SAP421 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|  4:45-5:15   |                                         B R E A K  T I M E                                                                   |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("|  5:15-6:00   |                    |                      | NC421 LAB CL1 MAIN |                   |                    | SAP421 CL2 MAIN    |\n");
        printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
        printf("|  6:00-7:00   |                    |                      | NC421 LAB CL1 MAIN |                   |                    |                    |\n");
	    printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
	    printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
        printf("| \n SUBJECT CODE     | SUBJECTS:                          |\n");
	    printf("| ELEC413   - Data Mining (Elective 3)                     |\n");
	    printf("| OS411     - Principles of Operating Systems              |\n");
	    printf("| AL222     - Algorithms and Complexity                    |\n");
	    printf("| THS422    - CS Thesis 2                                  |\n");
	    printf("| NC421     - Networks and Communication                   |\n");
	    printf("| SAP421    - Management Information System                |\n");
	}
	

    if (strcmp(accounts[idx].program, "BTVTED") == 0 || strcmp(accounts[idx].program, "EDUC1M1") == 0) {
    	
		printf("PROGRAM: BTVTED 1st Year - Bachelor in Technical Vocational Teacher Education Major in FSM\n\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("|  TIME        | MON                | TUE                 | WED                | THU                | FRI                | SAT			    |\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("|  7:00 - 8:00 |                    |                     |                    |                    |                    |                  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  8:00 - 8:45 | TLE101 LAB CL2-MAIN|                     |                    |                    |                    | FCC101 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  8:45 - 9:00 |                                   B R E A K T I M E                                                                        |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  9:00 - 10:00| TLE101 LAB CL2-MAIN|                     |                    |                    |                    | FCC101 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:00 - 10:45|                    |                     |                    |                    |                    | FCC101 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:45 - 11:15|                                   L U N C H   B R E A K                                                                    |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 11:15 - 12:00|                    |                     | GE102 104-ANNEX    |                    |                    | NSTP1 403-MAIN   |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 12:00 - 1:00 | TLE102 482-MAIN    | GE101 403-MAIN      |                    |                    |                    |                  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  1:00 - 2:00 |                    |                     |                    |                    |                    | NSTP1 403-MAIN   |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  2:00 - 2:45 |                    |                     | PATHFIT1 104-ANNEX |                    |                    | FCC102 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  2:45 - 3:00 |                                   B R E A K T I M E                                                                        |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  3:00 - 4:00 | PLS102 ANNEX       | TLE101 LEC 403-MAIN | PATHFIT1 104-ANNEX |                    |                    | FCC102 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  4:00 - 4:45 |                    |                     | GE103 104-ANNEX    |                    |                    | FCC102 403-MAIN  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  4:45 - 5:15 |                                   B R E A K T I M E                                                                        |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  5:15 - 6:00 |                    |                     | GE103 104-ANNEX    |                    |                    |                  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|  6:00 - 7:00 |                    |                     |                    |                    |                    |                  |\n");
		printf("|-------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| \n SUBJECT CODE     | SUBJECTS:                           |\n");
		printf("| GE101     - Understanding the Self                       |\n");
		printf("| GE102     - Readings in Philippine History               |\n");
		printf("| GE103     - Purposive Communication                      |\n");
		printf("| PLS102    - PhilTech Life and Spirit                     |\n");
		printf("| PATHFIT1  - Movement Competency Training                 |\n");
		printf("| TLE101    - Basic Drafting and Workshop Practice         |\n");
		printf("| TLE102    - Basic Electronics                            |\n");
		printf("| FCC101    - Fundamentals of Food Chemistry               |\n");
		printf("| FCC102    - Fundamentals of Food Processing              |\n");
		printf("| NSTP1     - National Service Training Program I (CWTS)   |\n");
	}
	
	if (strcmp(accounts[idx].program, "EDUC2N1") == 0) {
		printf("PROGRAM: EDUC 2nd Year - Bachelor in Technical Vocational Teacher Education Major in FSM\n\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| TIME         | MON                | TUE                  | WED                | THU               | FRI                | SAT                |\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| 7:00 - 8:00  |                    |                      |                    |                   |                    |   TLE104-MAIN      |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:00 - 8:45  |                    |                      |                    |                   |                    |   TLE104-MAIN      |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 8:45 - 9:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 9:00 - 10:00 |                    |                      |                    |                   |                    |   TLE104-MAIN      |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:00 - 10:45|                    |                      |                    |                   |                    |    GEE2 405-MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 10:45 - 11:15|                                 L U N C H   B R E A K                                                                        |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 11:15 - 12:00|                    |                      |                    | pck105 402-MAIN   |                    |    GEE2 405-MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 12:00 - 1:00 |                    |                      |                    | pck105 402-MAIN   |                    |     GEE2 405-MAIN  |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 1:00 - 2:00  |                    | GE112 - 405 MAIN     | PCK 104 - ANNEX    | pck105 402-MAIN   |                    |     GEE1 405-MAIN  |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:00 - 2:45  |  MAJOR 2 LAB ANNEX |                      | PCK 104 - ANNEX    | pck103 402-MAIN   |                    |    GEE1 405-MAIN   |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 2:45 - 3:00  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 3:00 - 4:00  | PATHFIT 3 104 annex|                      |                    | pck103 402-MAIN  |                     |                     |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:00 - 4:45  |                    |                      |                    | pck105 302-MAIN   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 4:45 - 5:15  |                                   B R E A K T I M E                                                                          |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 5:15 - 6:00  | PATHFIT 3 104 annex|                      |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("| 6:00 - 7:00  | PATHFIT 3 104 annex| PATHFIT 1 - 405 MAIN |                    |                   |                    |                    |\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++|\n");
		printf("| \nSUBJECTCODE | SUBJECT DESCRIP:                                     |\n");
		printf("| FCC 104       - The Teacher and the Community School culture and organizational leadership with focus on the Philippine tvet system | Mr. Vele\n");
		printf("| PCK 103       - The andragogy of learning including principles of traniners methodology                                             | Mr. Valenzuela\n");
		printf("| PCK 104       - Technology For teaching and Learning 1                                                                              | Mr. Icabande\n");
		printf("| PCK 105       - Assessment in Student Learning 1                                                                                    | Ms. Terosa\n");
		printf("| TLE 104       - Introduction to Agriculture and Fisheries                                                                           | Mr. Valenzuela\n");
		printf("| GEE 1         - Environmental science                                                                                               | Mr. Ornacho\n");
		printf("| GEE 2         - Reading visual Arts                                                                                                 | Mr. Matila\n");
		printf("| MAJOR 2       - Food Selection and preparation                                                                                      | Mr. Octavo\n");
		printf("| PATHFIT 3     - INDIVIDUAL/DUAL SPORTS                                                                                              | Ms. Rendora\n");
	}


	else {
		printf("No schedule available for your program yet.\n");
	}

	printf("\n(Note: This schedule is fixed per year and per program.)\n");
}


void student_enroll(int idx) {
	clearScreen();
	if (accounts[idx].class_count >= MAX_CLASSES) {
		printf("Class list full.\n");
		return;
	}
	printf("Enter class name: ");
	fgets(accounts[idx].classes[accounts[idx].class_count], MAX_CLASS_NAME, stdin);
	if (accounts[idx].classes[accounts[idx].class_count][strlen(accounts[idx].classes[accounts[idx].class_count])-1]=='\n')
		accounts[idx].classes[accounts[idx].class_count][strlen(accounts[idx].classes[accounts[idx].class_count])-1]='\0';
	accounts[idx].class_count++;
	printf("Class added!\n");
}

void student_request_certificate(int idx) {
	clearScreen();
	printf("Enter purpose of certificate: ");
	char purpose[100];
	fgets(purpose, sizeof(purpose), stdin);
	if (purpose[strlen(purpose)-1]=='\n') purpose[strlen(purpose)-1]='\0';
	printf("Certificate request submitted: %s\n", purpose);
}

/* ---------------- TEACHER ---------------- */
void teacher_menu(int idx) {
	int run = 1;
	while (run) {
		clearScreen();
		printf("--- TEACHER MENU (%s) ---\n", accounts[idx].fullname);
		printf("1) Time In/Out\n2) Class Attendance\n3) Schedule\n4) Class Record\n5) Sign Out\nChoose: ");
		int opt;
		scanf("%d",&opt);
		while(getchar()!='\n');
		switch(opt) {
			case 1:
				teacher_time(idx);
				break;
			case 2:
				teacher_attendance(idx);
				break;
			case 3:
				college_teacher_schedule(idx);
				break;
			case 4:
				teacher_class_record(idx);
				break;
			case 5:
				run = 0;
				break;
			default:
				printf("Invalid choice.\n");
				break;
		}
		if (run) pause_wait();
	}
}


void teacher_time(int idx) {
	clearScreen();
	printf("1) Time In\n2) Time Out\nChoose: ");
	int o;
	scanf("%d",&o);
	while(getchar()!='\n');
	if (o==1) {
		accounts[idx].time_in=1;
		printf("Time In recorded.\n");
	} else if (o==2) {
		accounts[idx].time_in=0;
		printf("Time Out recorded.\n");
	} else printf("Invalid.\n");
}

void teacher_attendance(int idx) {
	clearScreen();
	printf("Enter class name: ");
	char cls[100];
	fgets(cls, sizeof(cls), stdin);
	if (cls[strlen(cls)-1]=='\n') cls[strlen(cls)-1]='\0';
	printf("Enter student usernames present: ");
	char list[200];
	fgets(list, sizeof(list), stdin);
	if (list[strlen(list)-1]=='\n') list[strlen(list)-1]='\0';
	printf("Attendance saved for %s: %s\n", cls, list);
}

/* --------- Function to Display Colloge Teacher  --------- */

void college_teacher_schedule(int idx) {
	clearScreen();
	printf("------- COLLEGE TEACHER SCHEDULE ----------\n\n");

	if (strcmp(accounts[idx].program, "teacher") == 0 || strcmp (accounts[idx].program, "Teacher") == 0 ) {
		printf("PROGRAM: SIR CARL JIMENEZ\n\n");
		printf("|---------------------------------------------------------------------------------------------------------------------------------------|\n");
		printf("|      TIME	     |      MON            |      TUE        |       WED       |      THUS        |      FRI             |        SAT       |\n");
		printf("|----------------|---------------------|-----------------|-----------------|------------------|----------------------|------------------|\n");
		printf("|  7:00 - 8:00   |                     |                 |                 |                  |                      |                  |\n");
		printf("|  8:00 - 8:45   |                     |                 |                 |                  |                      |                  |\n");
		printf("|  8:45 - 9:00   |                                B R E A K T I M E                                                                     |\n");
		printf("|  9:00 - 10:00  |                     |                 |                 |                  |                      |                  |\n");
		printf("| 10:00 - 10:45  |                     |                 |                 |                  |                      |                  |\n");
		printf("| 10:45 - 11:15  |                               L U N C H   B R E A K                                                                  |\n");
		printf("| 11:15 - 12:00  | CC111 LEC 405 MAIN  |                 |                 |                  | CC112 LEC 405 MAIN   |                  |\n");
		printf("| 12:00 - 1:00   | CC112 CL1 MAIN      |                 |                 |                  | CC112 LEC 405 MAIN   |                  |\n");
		printf("| 1:00  - 2:00   | CC112 CL1 MAIN      |                 |                 |                  | CC111 LEC 405 MAIN   |                  |\n");
		printf("| 2:00  - 2:45   | CC112 CL1 MAIN      |                 |                 |                  |                      |                  |\n");
		printf("| 2:45  - 3:00   |                                B R E A K T I M E                                                                     |\n");
		printf("| 3:00  - 4:00   |                     |                 |                 |                  | CC111 LAB 406 MAIN   |                  |\n");
		printf("| 4:00  - 4:45   |                     |                 |                 |                  | CC111 LAB 406 MAIN   |                  |\n");
		printf("| 4:45  - 5:15   |                                B R E A K T I M E                                                                     |\n");
		printf("| 5:15  - 6:00   |                     |                 |                 |                  | CC111 LAB 406 MAIN   |                  |\n");
		printf("| 6:00  - 7:00   |                     |                 |                 |                  |                      |                  |\n");
		printf("|--------------------------------------------------------------------------------------------------------------------------------------|\n");
	}

}


void teacher_class_record(int idx) {
	clearScreen();
	printf("Class record area (for grades, notes, etc.)\n");
}

/* ---------------- REGISTRAR ---------------- */

void registrar_menu(int idx) {
	int run = 1;
	while (run) {
		clearScreen();
		printf("--- REGISTRAR MENU (%s) ---\n", accounts[idx].fullname);
		printf("1) Time In/Out\n2) View Student Records\n3) Sign Out\nChoose: ");
		int opt;
		scanf("%d",&opt);
		while(getchar()!='\n');
		switch(opt) {
			case 1:
				registrar_time(idx);
				break;
			case 2:
				registrar_view_students();
				break;
			case 3:
				run = 0;
				break;
			default:
				printf("Invalid.\n");
				break;
		}
		if (run) pause_wait();
	}
}

void registrar_time(int idx) {
	clearScreen();
	printf("1) Time In\n2) Time Out\nChoose: ");
	int o;
	scanf("%d",&o);
	while(getchar()!='\n');
	if (o==1) {
		accounts[idx].time_in=1;
		printf("Time In recorded.\n");
	} else if (o==2) {
		accounts[idx].time_in=0;
		printf("Time Out recorded.\n");
	} else printf("Invalid.\n");
}

void registrar_view_students() {
	clearScreen();
	printf("--- STUDENT RECORDS ---\n");
	int found=0;
	for (int i=0; i<account_count; i++) {

		if (accounts[i].role == ROLE_STUDENT) {
			printf("Name: %s | Program: %s | Classes: %d\n", accounts[i].fullname, accounts[i].program, accounts[i].class_count);
			found++;
		}
	}
	if (!found) printf("No student records found.\n");
}

/* ---------------- ADMIN ---------------- */

void admin_menu(int idx) {
	int run = 1;
	while (run) {
		clearScreen();
		printf("--- ADMIN MENU (%s) ---\n", accounts[idx].fullname);
		printf("1) Time In/Out\n2) List All Accounts\n3) Manage Faculty\n4) Sign Out\nChoose: ");
		int opt;
		scanf("%d",&opt);
		while(getchar()!='\n');
		switch(opt) {
			case 1:
				admin_time(idx);
				break;
			case 2:
				admin_list_accounts();
				break;
			case 3:
				admin_manage_faculty();
				break;
			case 4:
				run = 0;
				break;
			default:
				printf("Invalid.\n");
				break;
		}
		if (run) pause_wait();
	}
}

void admin_time(int idx) {
	clearScreen();
	printf("1) Time In\n2) Time Out\nChoose: ");
	int o;
	scanf("%d",&o);
	while(getchar()!='\n');
	if (o==1) {
		accounts[idx].time_in=1;
		printf("Admin Time In recorded.\n");
	} else if (o==2) {
		accounts[idx].time_in=0;
		printf("Admin Time Out recorded.\n");
	} else printf("Invalid.\n");
}

void admin_list_accounts() {
	clearScreen();
	printf("--- ALL ACCOUNTS ---\n");
	for (int i=0; i<account_count; i++) {
		const char *r = accounts[i].role==ROLE_STUDENT?"Student":accounts[i].role==ROLE_TEACHER?"Teacher":accounts[i].role==ROLE_REGISTRAR?"Registrar":"Admin";
		printf("%d) %s | %s | %s\n", i+1, accounts[i].fullname, accounts[i].username, r);
	}
}


void admin_manage_faculty() {
	clearScreen();
	printf("--- FACULTY LIST ---\n");
	int found=0;
	for (int i=0; i<account_count; i++) {
		if (accounts[i].role==ROLE_TEACHER) {
			printf("Teacher: %s | Username: %s\n", accounts[i].fullname, accounts[i].username);
			found++;
		}
	}
	if (!found) printf("No faculty found.\n");
}

