#include <stdlib.h>
#include <iostream>
#include "SeaField.h"
#include "BattleShip.h"

using namespace std;

BattleShip::~BattleShip()
{
	delete Field;
}

void BattleShip::Run_BattleShip()
{
	// 게임 초기화
	Initialize();

	printf("진행을 위해 아무키나 입력 하세요.\n");

	// 게임 로직
	while (true)
	{
		// 화면 클리어 전 키 입력
		int temp = getchar();
		system("cls");

		// 맵 출력
		Field->PrintSeaField();

		// 턴카운트 증가
		TurnCount++;
		printf("Turns Count = %d\n", TurnCount);

		// 남은 적 카운트 표시
		printf("남은 적함 = %d\n", EnemyCount);

		// 공격 진행
		Attack();

		// 게임 종료 여부 판단
		if (TurnCount >= 30 || EnemyCount <= 0)
		{
			break;
		}
	}


	if (TurnCount >= 30)
	{
		system("cls");

		// 맵 출력
		Field->PrintSeaField();

		printf("[패배] 모든 턴을 사용 했습니다.\n");
	}

	else if (EnemyCount <= 0)
	{
		printf("[승리] 모든 적을 격침 했습니다!\n");
	}
}

void BattleShip::Initialize()
{
	// 필드 생성
	Field = new SeaField();

	// 턴 카운트, 남은 적 초기화
	TurnCount = 0;
	EnemyCount = 4;
}

void BattleShip::Attack()
{
	// 플레이어 공격 좌표 입력
	printf("공격 좌표를 입력 하세요. => ");

	int InputX = 0; 
	int InputY = 0; 
	cin >> InputX >> InputY;

	// 입력 버퍼 정리
	cin.clear(); 
	cin.ignore(INT_MAX, '\n');

	// 입력 좌표의 적함 확인
	Ship* ship = Field->Areas[InputY][InputX]->Ship;

	// 이미 공격했었는지 체크
	if (Field->GetArea(InputX, InputY)->IsHitted() == true)
	{
		printf("이미 공격했던 지역입니다. \n");
		
		// 턴 횟수 1 감소
		TurnCount--;
	}

	// 해당 좌표에 이전에 공격한 적 없으면서 적함이 있는 경우 적함의 체력 감소
	else if (ship)
	{
		ship->Hit();

		if (ship->IsDead())
		{
			printf("공격 성공!  적함 격침!!\n");
			EnemyCount--;
		}
		else
		{
			printf("공격 성공!\n");
		}
	}

	// 비어있는 지역에 공격한 경우
	else
	{
		printf("공격 실패..\n");
	}

	// 입력 좌표의 공격표시 설정
	Field->Areas[InputY][InputX]->bHitted = true;
}



