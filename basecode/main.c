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
/* 구조체로 대체
static int player_pos[MAX_PLAYER]; player position
static int player_credit[MAX_PLAYER]; 학점
static int player_name[MAX_PLAYER][MAX_CHARNAME];
static int player_energy[MAX_PLAYER];
*/

typedef struct {
    char name[MAX_CHARNAME];
    int pos;
    int credit;
    int energy;
    int flag_graduated;
}smm_player_t;

smm_player_t* smm_players; /*동적메모리 할당*/

void generatePlayers(int n, int initEnergy); //generate a new player
void printPlayerStatus(void); //print all player status at the beginning of each turn
void goForward(int player, int step); //make player go "step" steps on the board (check if player is graduated)
void* findGrade(int player, char* lectureName); //find the grade from the player's grade history
int isGraduated(void); //check if any player is graduated
//function prototypes
#if 0
void printGrades(int player); //print grade history of the player
float calcAverageGrade(int player); //calculate average grade of the player
smmGrade_e takeLecture(int player, char *lectureName, int credit); //take the lecture (insert a grade of the player)
void printGrades(int player); //print all the grade history of the player
#endif

void generatePlayers(int n, int initEnergy) { /*몇 명 생성, 초기 에너지*/
    int i;
    smm_players = (smm_player_t*)malloc(n * sizeof(smm_player_t)); /*player n개에 대한 구조체, 포인터로 타입캐스팅*/

    for (i = 0; i < n; i++) {
        smm_players[i].pos = 0; /*집에서 시작*/
        smm_players[i].credit = 0; /*학점*/
        smm_players[i].energy = initEnergy; /*초기 에너지 받아옴*/
        smm_players[i].flag_graduated = 0; /*졸업 이전*/
        printf("Input %i-th player\'s name: ", i+1);
        scanf("%s", smm_players[i].name);
        fflush(stdin);
    }
}

void printPlayerStatus(void) {
    int i;
    for (i = 0; i < smm_player_nr; i++) {
        printf("%s - position: %i(%s), credit: %i, energy: %i\n", 
            smm_players[i].name, smm_players[i].pos, smmObj_getNodeName(smm_players[i].pos), smm_players[i].credit, smm_players[i].energy);
    }
}

void goForward(int player, int step) { /*주사위 개수만큼 player 이동시킴*/
    int i;
    void* ptr;
    ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos); /*변수가 들어있는 칸의 데이터를 가져옴*/
    printf("start from %i(%s) (%i)\n",
        smm_players[player].pos, smmObj_getObjectName(ptr), step); /*칸 번호와 이름, smm_players[player].pos를 포인터로 수정(get함수 호출 전부 수정해야)*/
    for (i = 0; i < step; i++) { /*1씩 step만큼 더한다*/
        smm_players[player].pos = (smm_players[player].pos + 1) % smm_board_nr; /*보드 안 넘어가게*/
        printf(" => moved to %i(%s)\n", 
            smm_players[player].pos, smmObj_getObjectName(smm_players[player].pos)); /*칸 번호와 이름*/
    }
}

void* findGrade(int player, char* lectureName) { /*(몇 번째 player가, 어떤 강의를 찾는지 입력), db에서 들은 성적 찾아야*/
    int size = smmdb_len(LISTNO_OFFSET_GRADE + player);
    int i;
    for (i = 0; i < size; i++) { /*내가 찾는 과목인지 확인*/
        void* ptr = smmdb_getData(LISTNO_OFFSET_GRADE + player, i); /*리스트 번호의 0, 1, 2...번째 돌아가며 데이터 끄집어냄*/
        if (strcmp(smmObj_getObjectName(ptr), lectureName) == 0) { /*함수의 반환값이 그 과목의 이름이 찾고자 하는 이름(lectureName)과 같은지 확인, 들은 과목 중 lectureName이 있다면*/
            return ptr;
        } 
    }
    return NULL;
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
    printf("Press any key to roll a die (press g to see grade): ");
    c = getchar();
    int x;
    while ((x = getchar()) != '\n' && x != EOF) {}
    
#if 0
    if (c == 'g')
        printGrades(player); /*현재 player의 성적 출력*/
#endif
    
    return (rand()%MAX_DIE + 1);
}


//action code when a player stays at a node
void actionNode(int player) /*player에 대해 action 지시*/
{
    void* ptr = smmdb_getData(LISTNO_NODE, smm_players[player].pos); /*보드 칸에 대한 정보 가져옴*/

    int type = smmObj_getNodeType(ptr);
    int credit = smmObj_getNodeCredit(ptr);
    int energy = smmObj_getNodeEnergy(ptr);
    int grade;
    void* gradePtr;
    switch(type)
    {
        case SMMNODE_TYPE_LECTURE:
        if (findGrade(player, lectureName) == NULL) { /*(대상으로 하는 과목명, 과목명이 성적표에 있으면 그 과목의 구조체 포인터 변수(메모리 주소) 반환, 못 찾으면 NULL 반환)*/
            smm_players[player].credit += credit; /*학점 더해주기*/
            smm_players[player].energy -= energy; /*에너지 빼주기*/
            grade = rand() % SMMNODE_MAX_GRADE; /*grade 0~12 중 랜덤 생성*/
            gradePtr = smmObj_genObject(smmObj_getObjectName(ptr), SMMNODE_OBJTYPE_GRADE, type, credit, energy, grade); /*db에서 가져온 구조체 포인터 변수를 get함수에 넣어서 name이 나오게끔*/
            smmdb_addTail(LISTNO_OFFSET_GRADE + player, gradePtr); /*몇 번째 player의 성적 저장하는 리스트*/
        }
            break;

        case SMMNODE_TYPE_RESTAURANT: 
            smm_players[player].energy += energy;
            break;

        case SMMNODE_TYPE_LABORATORY:

            break;

        case SMMNODE_TYPE_HOME:
            smm_players[player].energy += energy;
            if (smm_players[player].credit >= GRADUATE_CREDIT) {
                smm_players[player].flag_graduated = 1;
            }
            break;

        case SMMNODE_TYPE_GOTOLAB:
            break;

        case SMMNODE_TYPE_FOODCHANCE:
            break;

        case SMMNODE_TYPE_FESTIVAL:
            break;
        
        default:
            break;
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
    while (fscanf(fp, "%s %i %i %i", name, &type, &credit, &energy) == 4 ) //read a node parameter set 한 줄씩 가져오는 코드, fscanf() 반환값이 4여야 함
    {
        //store the parameter set
        void* ptr;
        printf("%s %i %i %i\n", name, type, credit, energy);
        ptr = smmObj_genObject(name, SMMNODE_OBJTYPE_BOARD, type, credit, energy, 0); /*food card config, festival card config 에서도 쓰여야*/
        smm_board_nr = smmdb_addTail(LISTNO_NODE, ptr); /*함수 실행해서 database(linked list)에 집어 넣음, LISTNO_NODE번 linked list의 가장 끝에 새로 만든 보드 칸 정보 집어넣음, 최종 보드칸의 개수 반환*/
    }
    fclose(fp);
    printf("Total number of board nodes : %i\n", smm_board_nr);
    
    
#if 0
    //2. food card config 
    if ((fp = fopen(FOODFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FOODFILEPATH);
        return -1;
    }
    
    printf("\n\nReading food card component......\n");
    while () //read a food parameter set
    {
        //store the parameter set
    }
    fclose(fp);
    printf("Total number of food cards : %i\n", smm_food_nr);

    
    
    //3. festival card config 
    if ((fp = fopen(FESTFILEPATH,"r")) == NULL)
    {
        printf("[ERROR] failed to open %s. This file should be in the same directory of SMMarble.exe.\n", FESTFILEPATH);
        return -1;
    }
    
    printf("\n\nReading festival card component......\n");
    while () //read a festival card string
    {
        //store the parameter set
    }
    fclose(fp);
    printf("Total number of festival cards : %i\n", smm_festival_nr);
    
    
#endif
    //2. Player configuration ---------------------------------------------------------------------------------
    
    do
    {
        //input player number to player_nr
        printf("Input player number: ");
        scanf("%i", &smm_player_nr); /*플레이어 수 입력 받기*/
        /*fflush(stdin);*/ 
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        if (smm_player_nr <= 0 || smm_player_nr > MAX_PLAYER) printf("Invalid player number.\n");
    }
    while (smm_player_nr <= 0 || smm_player_nr > MAX_PLAYER); /*player 수 한정*/
    generatePlayers(smm_player_nr, smmObj_getObjectEnergy(smmdb_getData(SMMNODE_OBJTYPE_BOARD, 0))); /*집에서 에너지 초기값 가져옴*/
    /*smmObj_getNodeEnergy(0)를 smmObj_getObjectEnergy(smmdb_getData(SMMNODE_OBJTYPE_BOARD, 0))로 대체*/
    
 
    //3. SM Marble game starts ---------------------------------------------------------------------------------
    /*게임 실질적 play 구현*/
    while (isGraduated() == 0) //is anybody graduated?
    {
        int die_result;
        
        //4-1. initial printing
        printPlayerStatus();
        
        //4-2. die rolling (if not in experiment)
        die_result = rolldie(turn); /*몇 번째 player -> turn*/
        
        //4-3. go forward
        goForward(turn, die_result); /*몇 번째 플레이어, 몇 칸*/
        
        /*예외: 집은 정지 안 하고 지나가도 action해야 함 -> if문 작성*/
		//4-4. take action at the destination node of the board
        actionNode(turn);
        
        //4-5. next turn
        turn = (turn + 1) % smm_player_nr;
    }

    free(smm_players); /*동적할당한 메모리 free*/

    system("PAUSE");
    return 0;
}
