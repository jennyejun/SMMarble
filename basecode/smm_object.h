//
//  smm_object.h
//  SMMarble object
//
//  Created by Juyeop Kim on 2023/11/05.
//

#ifndef smm_object_h
#define smm_object_h

/* node type :
    lecture,
    restaurant,
    laboratory,
    home,
    experiment,
    foodChance,
    festival
*/

/*노드 유형(NODETYPE) 0~6으로 정의*/
#define SMMNODE_TYPE_LECTURE           0 /*0번이 강의 유형 의미*/
#define SMMNODE_TYPE_RESTAURANT        1
#define SMMNODE_TYPE_LABORATORY        2
#define SMMNODE_TYPE_HOME              3
#define SMMNODE_TYPE_GOTOLAB           4
#define SMMNODE_TYPE_FOODCHANCE        5
#define SMMNODE_TYPE_FESTIVAL          6

#define SMMNODE_OBJTYPE_BOARD   0 /*objType에 대해 매크로로 정의*/
#define SMMNODE_OBJTYPE_GRADE   1
#define SMMNODE_OBJTYPE_FOOD    2
#define SMMNODE_OBJTYPE_FEST    3
#define SMMNODE_OBJTYPE_LEC     4

/* grade :
    A+,
    A0,
    A-,
    B+,
    B0,
    B-,
    C+,
    C0,
    C-
*/

#define SMMNODE_MAX_GRADE       9

#define SMMNODE_GRADE_AP        0
#define SMMNODE_GRADE_A0        1
#define SMMNODE_GRADE_AM        2
#define SMMNODE_GRADE_BP        3
#define SMMNODE_GRADE_B0        4
#define SMMNODE_GRADE_BM        5
#define SMMNODE_GRADE_CP        6
#define SMMNODE_GRADE_C0        7
#define SMMNODE_GRADE_CM        8



#define SMMNODE_LAB_SUCCESS     4 /*주사위 눈 범위에서 실험 성공 기준값을 랜덤으로 지정*/

//object generation
void* smmObj_genObject(char* name, int objType, int type, int credit, int energy, int grade);


char* smmObj_getObjectName(void* ptr);
int smmObj_getObjectType(void* ptr);
int smmObj_getObjectEnergy(void* ptr);
char* smmObj_getTypeName(void* ptr);
int smmObj_getObjectCredit(void* ptr);
char* smmObj_getGradeName(void* ptr);


//member retrieving


//element to string



#endif /* smm_object_h */
