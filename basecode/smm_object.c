//
//  smm_node.c
//  SMMarble
//
//  Created by Juyeop Kim on 2023/11/05.
//
#define _CRT_SECURE_NO_WARNINGS
#include "smm_common.h"
#include "smm_object.h"
#include <string.h>

/*배열 크기 - 매크로 선언(임시)*/
#define MAX_NODENR      100 /*최대 100개 저장*/
#define MAX_NODETYPE    7

static char smmObj_nodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotolab",
    "foodChance",
    "festival"
}; /*2차원 배열, MAX_NODETYPE 7개의 이름 정의, 최대 200글자*/

static char smmObj_gradeName[SMMNODE_MAX_GRADE][MAX_CHARNAME] = {
    "A+", 
    "A0", 
    "A-",
    "B+", 
    "B0", 
    "B-",
    "C+", 
    "C0", 
    "C-"
};


typedef struct {
    char name[MAX_CHARNAME];
    int objType; /*보드 칸, 축제 카드, 음식 카드, 성적 중 무엇 뜻하는지*/
    int type;
    int credit;
    int energy;
    int grade;
}smmObj_object_t;


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade)
{
    smmObj_object_t* ptr; /*배열에서 포인터로*/
    ptr = (smmObj_object_t*)malloc(sizeof(smmObj_object_t));
    strcpy(ptr->name, name); /*문자열 복사*/
    ptr->type = type; /*현재의 다음 index에 저장*/
    ptr->objType = objType;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return ((void*)ptr); /*총 몇 개 저장? 만든 포인터 메모리 주소 넘겨줌, void포인터로 반환*/
}

//member retrieving
char* smmObj_getObjectName(void *ptr) { /*몇 번째 칸인지 메모리 주소를 입력 받음*/
    /*저장된 데이터를 외부에서 접근할 수 있게 해주는 함수*/
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;
    return (objPtr->name); /*구조체 접근*/
}

int smmObj_getObjectType(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;
    return (objPtr->type);
}

int smmObj_getObjectCredit(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;
    return (objPtr->credit); /*return (smmObj_board[node_nr].credit);*/
}

int smmObj_getObjectEnergy(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;
    return (objPtr->energy);
}

char* smmObj_getTypeName(void* ptr) { /*objType, 앞 함수는 int node_nr을 입력으로 받음(차이점)*/
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr; /*smmObj_nodeName[MAX_NODETYPE][MAX_CHARNAME]*/
    return (objPtr->objType); /*smmNodeName[type] -> smmObj_nodeName[node_type]*/
}

char* smmObj_getGradeName(void* ptr) /*grade*/
{
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr; /*smmObj_gradeName[SMMNODE_MAX_GRADE][MAX_CHARNAME]*/
    
    return (smmObj_gradeName[objPtr->grade]); /*smmGradeName[grade] -> smmObj_gradeName[grade]*/
}


