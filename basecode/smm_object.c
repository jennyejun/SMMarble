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
}; /*MAX_NODETYPE 7개의 이름 정의, 최대 200글자*/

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
    int objType; /*보드 칸, 음식카드, 축제카드, 성적 중 무엇 뜻하는지*/
    int type;
    int credit;
    int energy;
    int grade;
}smmObj_object_t;


//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade)
{
    smmObj_object_t* ptr; 
    ptr = (smmObj_object_t*)malloc(sizeof(smmObj_object_t));
    strcpy(ptr->name, name);
    ptr->type = type; 
    ptr->objType = objType;
    ptr->credit = credit;
    ptr->energy = energy;
    ptr->grade = grade;

    return ((void*)ptr); 
}

//member retrieving
char* smmObj_getObjectName(void *ptr) { /*저장된 데이터를 외부에서 접근할 수 있게 해주는 함수*/
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;

    return (objPtr->name); /*구조체 접근*/
}

int smmObj_getObjectType(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;

    return (objPtr->type);
}

int smmObj_getObjectCredit(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;

    return (objPtr->credit); 
}

int smmObj_getObjectEnergy(void* ptr) {
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr;

    return (objPtr->energy);
}

char* smmObj_getTypeName(void* ptr) { 
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr; 

    return (objPtr->objType); 
}

char* smmObj_getGradeName(void* ptr) 
{
    smmObj_object_t* objPtr = (smmObj_object_t*)ptr; 
    
    return (smmObj_gradeName[objPtr->grade]); 
}