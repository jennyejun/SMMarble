//
//  main.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "smm_object.h"
#include "smm_database.h"
#include "smm_common.h"


#define BOARDFILEPATH "marbleBoardConfig.txt"
#define FOODFILEPATH "marbleFoodConfig.txt"
#define FESTFILEPATH "marbleFestivalConfig.txt"


//board configuration parameters
static int smm_board_nr;
static int smm_food_nr;
static int smm_festival_nr;
static int smm_player_nr;


typedef struct {
    char name[MAX_CHARNAME];
    int pos;
    int credit;
    int energy;
    int flag_graduated;
    int flag_lab; /*flag_lab가 1이면 실험중 상태*/
}smm_player_t;

smm_player_t* smm_players; /*동적메모리 할당*/

//function prototypes
void generatePlayers(int n, int initEnergy); //generate a new player
void printPlayerStatus(void); //print all player status at the beginning of each turn
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void* findGrade(int player, char* lectureName); //find the grade from the player's grade history
void printGrades(int player); //print all the grade history of the player
char returnLabStatus(int status); //실험 중 상태이면 'O', 아닐 경우 'X'를 반환
int takeLecture(int player, char* lectureName, int credit); //take the lecture (insert a grade of the player)
int isGraduated(void); //check if any player is graduated


void generatePlayers(int n, int initEnergy) {
    int i;
    smm_players = (smm_player_t*)malloc(n * sizeof(smm_player_t));

    for (i = 0; i < n; i++) {
        smm_players[i].pos = 0; /*집에서 시작*/
        smm_players[i].flag_lab = 0; /*flag_lab가 1로 바뀌면 실험 중 상태*/
        smm_players[i].credit = 0;
        smm_players[i].energy = initEnergy; /*초기 에너지*/
        smm_players[i].flag_graduated = 0; /*졸업 이전*/
        printf("Input %i-th player\'s name: ", i+1);
        scanf("%s", smm_players[i].name);
        int x;
        while ((x = getchar()) != '\n' && x != EOF) {}
    }
}

char returnLabStatus(int status) { //실험 중 상태이면 'O', 아닐 경우 'X'를 반환
    char labstatus;
    if (status == 1) {
        labstatus = 'O';
    }
    else labstatus = 'X';
    return (labstatus);
}

void printPlayerStatus(void) {
    int i;
    for (i = 0; i < smm_player_nr; i++) {
        void* ptr;
        ptr = smmdb_getData(LISTNO_NODE, smm_players[i].pos);
        printf("%s - position: %i(%s), experiment status: %c, credit: %i, energy: %i\n", 
            smm_players[i].name, smm_players[i].pos, smmObj_getObjectName(ptr), returnLabStatus(smm_players[i].flag_lab), smm_players[i].credit, smm_players[i].energy);
    }
}

void goForward(int player, int step) { 
    int i;
    void* ptr;
    ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos); 
    printf("%s start from %i(%s) (%i)\n", smm_players[player].name, smm_players[player].pos, smmObj_getObjectName(ptr), step); 
    for (i = 0; i < step; i++) { /*1씩 step만큼 더한다*/
        smm_players[player].pos = (smm_players[player].pos + 1) % smm_board_nr; /*보드 넘어가지 않도록 함*/
        ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos);
        int energy = smmObj_getObjectEnergy(ptr);
        if ((smmObj_getObjectType(ptr) == SMMNODE_TYPE_HOME)) { /*집 지나가는 순간 지정된 보충 에너지만큼 현재 에너지에 더해짐*/
            smm_players[player].energy += energy;
            if (smm_players[player].credit >= GRADUATE_CREDIT) { /*graduate credit 넘긴 상태로 집 지나가면 더 전진하지 않고 졸업*/
                smm_players[player].flag_graduated = 1;
                printf(" => moved to %i(%s)\n", smm_players[player].pos, smmObj_getObjectName(ptr));
                break; 
            }
        }
        if ((i == step - 1) && (smmObj_getObjectType(ptr) == SMMNODE_TYPE_HOME)) { /*도착지가 우리집인 경우 에너지 중복 추가 발생 방지*/
            smm_players[player].energy -= energy;
        }
        printf(" => moved to %i(%s)\n", smm_players[player].pos, smmObj_getObjectName(ptr)); /*player가 거치는 노드 이름 출력*/
    }
}

void* findGrade(int player, char* lectureName) { 
    int size = smmdb_len(LISTNO_OFFSET_GRADE + player);
    int i;
    for (i = 0; i < size; i++) { 
        void* ptr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        if (strcmp(smmObj_getObjectName(ptr), lectureName) == 0) { 
            return ptr;
        } 
    }
    return NULL;
}

void printGrades(int player) { //print grade history of the player
    int size = smmdb_len(LISTNO_OFFSET_GRADE + player);
    int i;
    void* ptr;
    for (i = 0; i < size; i++) { 
        ptr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i);
        printf("%s (%i credits) %s\n", smmObj_getObjectName(ptr), smmObj_getObjectCredit(ptr), smmObj_getGradeName(ptr)); /*player가 수강한 강의의 이름, 학점, 성적을 각각 출력*/
    }
}

int takeLecture(int player, char* lectureName, int credit) { //take the lecture (insert a grade of the player)
    char d;
    printf("TAKE or DROP the lecture (press t or d): "); /*강의 수강 혹은 드랍을 선택할 수 있음*/
    d = getchar();
    int x;
    while ((x = getchar()) != '\n' && x != EOF) {}
    if (d == 't')
        return 1;
    else 
        return 0;
}


int isGraduated(void) { /*게임 종료 조건*/
    int i;
    for (i = 0; i < smm_player_nr; i++) {
        if (smm_players[i].flag_graduated == 1) 
            return 1;
    }
    return 0;
}

int rolldie(int player)
{
    char c;
    while (1) {
        printf("\nPress any key to roll a die (press g to see grade): ");
        c = getchar();

        int x;
        while ((x = getchar()) != '\n' && x != EOF) {}

        if (c != 'g') break;
        else {
            printGrades(player); /*현재 player의 성적 출력*/
        }
    }

    return (rand() % MAX_DIE + 1);
}

 
//action code when a player stays at a node
int gotolab = 0; /*실험 노드 거쳐 실험실 도착하지 않는 한 gotolab은 0 유지*/
int actionNode(int player) 
{
    void* ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos); /*보드 칸에 대한 정보 가져옴*/
    int type = smmObj_getObjectType(ptr);
    int credit = smmObj_getObjectCredit(ptr);
    int energy = smmObj_getObjectEnergy(ptr);
    int grade;
    void* gradePtr;
    char mission[MAX_CHARNAME]; /*축제카드 골라 미션 수행하기 위한 변수*/

    switch (type)
    {
    case SMMNODE_TYPE_LECTURE:
        if (findGrade(player, smmObj_getObjectName(ptr)) == NULL) { 
            printf("수강 이력이 없습니다.\n");
            if (takeLecture(player, smmObj_getObjectName(ptr), credit) == 1) { /*수강 or 드랍 중 수강 선택*/
                smm_players[player].credit += credit; /*학점 더해주기*/
                smm_players[player].energy -= energy; /*에너지 빼주기*/
                grade = rand() % SMMNODE_MAX_GRADE; /*grade 0~12 중 랜덤 생성*/
                gradePtr = smmObj_genObject(smmObj_getObjectName(ptr), SMMNODE_OBJTYPE_GRADE, type, credit, energy, grade);
                smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradePtr); 
            }
        }
        else printf("수강 이력이 있습니다.\n"); 
        break;

    case SMMNODE_TYPE_RESTAURANT:
        smm_players[player].energy += energy;
        break;

    case SMMNODE_TYPE_LABORATORY: /*실험실: 실험을 하는 노드*/
        while (smm_players[player].flag_lab == 1) { /*실험 중 상태일 경우*/
            if ((rand() % MAX_DIE + 1) < SMMNODE_LAB_SUCCESS) { /*주사위 굴려서 성공 기준값 미만이면 실험중 상태로 머무름*/
                printf("Experiment Failed.\n");
                smm_players[player].energy -= energy; 
            }
            else{ /*주사위 굴려서 성공 기준값 이상이면*/
                printf("Experiment Success!\n");
                smm_players[player].energy -= energy;
                smm_players[player].flag_lab = 0; /*실험 종료*/
            }
            break;
        }
        break;

    case SMMNODE_TYPE_HOME:
        smm_players[player].energy += energy;
        if (smm_players[player].credit >= GRADUATE_CREDIT) {
            smm_players[player].flag_graduated = 1;
        }
        break;

    case SMMNODE_TYPE_GOTOLAB:
        smm_players[player].flag_lab = 1; /*실험 노드에 머물러야 실험중 상태로 전환*/
        void* ptr;
        ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos);
        printf("move from %i(%s)\n", smm_players[player].pos, smmObj_getObjectName(ptr));
        while (smmObj_getObjectType(ptr) != 2) { /*실험실 나올 때까지 뒤로 한 칸씩 이동*/
            smm_players[player].pos = (smm_players[player].pos - 1) % smm_board_nr;
            ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos);
            printf(" => moved to %i(%s)\n", smm_players[player].pos, smmObj_getObjectName(ptr));
            continue;
        gotolab = 1; /*실험 노드 거쳐 실험실 도착하면 gotolab이 1로 전환*/
        break;

    case SMMNODE_TYPE_FOODCHANCE: { 
        void* ptr = smmdb_getData(LISTNO_FOODCARD, rand() % smm_food_nr);
        energy = smmObj_getObjectEnergy(ptr);
        smm_players[player].energy += energy;
        break;
    }
    case SMMNODE_TYPE_FESTIVAL: { /*축제카드 한 장 랜덤으로 골라 명시된 미션 수행*/
        void* ptr = smmdb_getData(LISTNO_FESTCARD, rand() % smm_festival_nr);
        printf("%s ", smmObj_getObjectName(ptr));
        scanf("%s", mission);
        int x;
        while ((x = getchar()) != '\n' && x != EOF) {}
        break;
    }
    default:
        break;
        }
    }
}


int main(int argc, const char * argv[]) {
    
    FILE* fp;
    char name[MAX_CHARNAME];
    int type;
    int credit;
    int energy;
    int turn = 0;
    
    smm_board_nr = 0;
    smm_food_nr = 0;
    smm_festival_nr = 0;
    
    srand(time(NULL));
    
    
    //1. import parameters ---------------------------------------------------------------------------------
    //1-1. boardConfig 
    if ((fp = fopen(BOARDFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", BOARDFILEPATH);
        getchar();
        return -1;
    }
    
    printf("Reading board component......\n");
    while (fscanf(fp, "%s %i %i %i", name, &type, &credit, &energy) == 4) //read a node parameter set
    {
        //store the parameter set
        void* ptr;
        printf("%s %i %i %i\n", name, type, credit, energy);
        ptr = smmObj_genObject(name, SMMNODE_OBJTYPE_BOARD, type, credit, energy, 0); 
        smmdb_addTail(LISTNO_NODE, ptr); 
        smm_board_nr = smmdb_len(LISTNO_NODE);
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", smm_board_nr);
    
    

    //2. food card config 
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        getchar();
        return -1;
    }
    
    printf("\n\nReading food card component......\n");
    while (fscanf(fp, "%s %i", name, &energy) == 2) //read a food parameter set
    {
        //store the parameter set
        void* ptr;
        printf("%s %i\n", name, energy);
        ptr = smmObj_genObject(name, SMMNODE_OBJTYPE_FOOD, 0, 0, energy, 0);
        smmdb_addTail(LISTNO_FOODCARD, ptr);
        smm_food_nr = smmdb_len(LISTNO_FOODCARD);
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", smm_food_nr);

    
    //3. festival card config 
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        getchar();
        return -1;
    }
    
    printf("\n\nReading festival card component......\n");
    while (fscanf(fp, "%s", name) == 1) //read a festival card string
    {
        //store the parameter set
        void* ptr;
        printf("%s\n", name);
        ptr = smmObj_genObject(name, SMMNODE_OBJTYPE_FEST, 0, 0, 0, 0);
        smmdb_addTail(LISTNO_FESTCARD, ptr);
        smm_festival_nr = smmdb_len(LISTNO_FESTCARD);
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", smm_festival_nr);
    
    
    //2. Player configuration ---------------------------------------------------------------------------------
    
    do
    {
        //input player number to player_nr
        printf("\n\nInput player number: ");
        scanf("%i", &smm_player_nr);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        if (smm_player_nr <= 0 || smm_player_nr > MAX_PLAYER) printf("Invalid player number.\n");
    }
    while (smm_player_nr <= 0 || smm_player_nr > MAX_PLAYER); /*player 수 한정*/
    generatePlayers(smm_player_nr, smmObj_getObjectEnergy(smmdb_getData(SMMNODE_OBJTYPE_BOARD, 0))); /*우리집에서 에너지 초기값 가져옴*/
    
 
    //3. SM Marble game starts ---------------------------------------------------------------------------------
    while (isGraduated() == 0) //is anybody graduated?
    {
        int die_result;
        
        //4-1. initial printing
        printPlayerStatus();
        
        //4-2. die rolling (if not in experiment)
        die_result = rolldie(turn); 
        if (smm_players[turn].flag_lab == 1) die_result = 0; /*실험 중 상태일 경우, 실험 실패하면 이동 불가(주사위 결과 0으로 설정)*/

        //4-3. go forward
        goForward(turn, die_result);
        
		//4-4. take action at the destination node of the board
        actionNode(turn);
        if (gotolab == 1) { /*실험 노드 거쳐 실험실 도착하면 실험 수행*/
            actionNode(turn);
            gotolab = 0;
        }
        
        //4-5. next turn
        turn = (turn + 1) % smm_player_nr;
    } 
    if (turn == 0) turn = smm_player_nr - 1; 
    else turn = turn - 1;

    void* ptr = smmdb_getData(LISTNO_NODE, smm_players[turn].pos);
    printf("\n\n%s Graduated! Congratulations.\n", smm_players[turn].name);

    printGrades(turn); /*성적 출력*/
    printf("Total Credit: %i\n", smm_players[turn].credit); /*학점(credit) 출력*/
    printf("\n");

    free(smm_players); /*동적할당한 메모리 free*/
    system("PAUSE");
    return 0;
}
