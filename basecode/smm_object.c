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
#define MAX_GRADE       9

/*노드 유형(NODETYPE)이 0~6으로 정의*/
#define SMMNODE_TYPE_LECTURE           0 /*0번이 강의 유형 의미한다*/
#define SMMNODE_TYPE_RESTAURANT        1
#define SMMNODE_TYPE_LABORATORY        2
#define SMMNODE_TYPE_HOME              3
#define SMMNODE_TYPE_GOTOLAB           4
#define SMMNODE_TYPE_FOODCHANCE        5
#define SMMNODE_TYPE_FESTIVAL          6

static char smmNodeName[MAX_NODETYPE][MAX_CHARNAME] = {
    "lecture",
    "restaurant",
    "laboratory",
    "home",
    "gotolab",
    "foodChance",
    "festival"
}; /*2차원 배열, MAX_NODETYPE 7개의 이름 정의, 최대 200글자*/


/*읽어온 것들 저장하기 위한 배열, 노드의 정보를 배열 형태로 저장*/
static int smm_nodeNr = 0; /*정보 몇 개의 집합인지*/
static char smm_name[MAX_NODENR][MAX_CHARNAME]; /*이름 하나가 또 배열 -> 2차원, 하나의 이름은 200자 공간 안에 저장, 이름은 최대 100개 저장*/
static int smm_type[MAX_NODENR];
static int smm_credit[MAX_NODENR];
static int smm_energy[MAX_NODENR];

//object generation
/*노드 생성: main이 텍스트 파일에서 가져온 정보를 위 배열에 저장하는 함수*/
int smmObj_genNode(char* name, int type, int credit, int energy)
{
    strcpy(smm_name[smm_nodeNr], name); /*문자열 복사*/
    smm_type[smm_nodeNr] = type; /*현재의 다음 index에 저장*/
    smm_credit[smm_nodeNr] = credit;
    smm_energy[smm_nodeNr] = energy;

    smm_nodeNr++;

    return (smm_nodeNr); /*총 몇 개 저장?*/
}



//member retrieving
char* smmObj_getName(int node_nr) { /*몇 번째 칸인지 입력 받음*/
    /*저장된 데이터를 외부에서 접근할 수 있게 해주는 함수*/
    return (smm_name[node_nr]);
}

int smmObj_getType(int node_nr) {
    return (smm_type[node_nr]);
}

char* smmObj_getTypeName(int node_nr) {
    return (smmNodeName[smm_type[node_nr]]);
}


#if 0
//element to string
char* smmObj_getNodeName(smmNode_e type)
{
    return smmNodeName[type];
}

char* smmObj_getGradeName(smmGrade_e grade)
{
    return smmGradeName[grade];
}
#endif
