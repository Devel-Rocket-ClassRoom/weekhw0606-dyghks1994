#include <iostream>
#include "Utils.h"
#include "Ship.h"
#include "SeaField.h"

using namespace std;

SeaField::SeaField()
{
	Initialize();
}

SeaField::~SeaField()
{
	// Areas 해제
	Release();
}

void SeaField::Initialize()
{
	printf("배틀쉽 게임 시작(초기화) ! \n");

	// 필드(Area) 초기화
	for (int y = 0; y < SeaFieldHeightSize; y++)
	{
		for (int x = 0; x < SeaFieldWidthSize; x++)
		{
			Areas[y][x] = new Area();
		}
	}

	// 초기화된 맵에 적함 배치
	SpawnEnemyShip();
}

void SeaField::Release()
{
	// 각 좌표별 에어리어에서 적함이 있는지 확인하고 delete
	for (int y = 0; y < SeaFieldHeightSize; y++)
	{
		for (int x = 0; x < SeaFieldWidthSize; x++)
		{
			if (Areas[y][x]->Ship != nullptr)
			{
				delete Areas[y][x]->Ship; 
			}
		}
	}

	for (int y = 0; y < SeaFieldHeightSize; y++)
	{
		for (int x = 0; x < SeaFieldWidthSize; x++)
		{
			delete Areas[y][x];
		}
	}
}

Area* SeaField::GetAreas() const
{
	return Areas[0][0];
}


Area* SeaField::GetArea(const int InX, const int InY) const
{
	return Areas[InY][InX];
}

void SeaField::PrintSeaField() const
{
	// 컴퓨터쪽 출력판
	printf("   0  1  2  3  4  5  6  7  8  9\n");
	
	for (int y = 0; y < SeaFieldHeightSize; y++)
	{
		printf("%d  ", y);
		for(int x = 0; x < SeaFieldWidthSize; x++)
		{
			// 해당 좌표에 적함이 없으면
			if (GetArea(x, y)->IsShip() == false)
			{
				printf(".  ");
			}
			
			// 적함이 있으면
			else
			{
				printf("S  ");
			}
		}
		printf("\n");
	}

	// 플레이어쪽 출력판
	printf("   0  1  2  3  4  5  6  7  8  9\n");

	for (int y = 0; y < SeaFieldHeightSize; y++)
	{
		printf("%d  ", y);
		for (int x = 0; x < SeaFieldWidthSize; x++)
		{
			Area* area = GetArea(x, y);

			// 해당 좌표에 공격을 한적이 없으면
			if (area->IsHitted() == false)
			{
				printf(".  ");
			}

			// 해당 좌표에 공격을 했었고
			else
			{
				// 적함이 없는 위치면
				if (area->IsShip() == false)
				{
					printf("O  ");
				}

				// 적함이 있는 위치면
				else
				{
					printf("X  ");	// X 표시
				}

			}

		}
		printf("\n");
	}
}

void SeaField::SpawnEnemyShip()
{
	// 5칸, 4칸, 3칸, 2칸 크기의 각 전함을
	// 맵 안에 가로세로 랜덤으로 배치

	for (int ShipSize = 5; ShipSize >= 2; ShipSize--)
	{
		while (true)
		{
			int randomX = GetRandomRange(0, 9);
			int randomY = GetRandomRange(0, 9);

			// 랜덤좌표에서 가로, 세로 중 가능한 방향을 선택
			SpawnDir dir = SelectSpawnDir(randomX, randomY, ShipSize);

			// 가로 배치하고 break
			if (dir == SpawnDir::Horizontal)
			{
				Ship* ship = new Ship({ randomX, randomY }, ShipSize, Areas, dir);

				for (int x = 0; x < ShipSize; x++)
				{
					// 적함이 배치될 Area들에 적함 배치(포인터 연결)
					Areas[randomY][randomX + x]->Ship = ship;
				}

				break;
			}

			// 세로로 배치하고 break
			else if (dir == SpawnDir::Vertical)
			{
				Ship* ship = new Ship({ randomX, randomY }, ShipSize, Areas, dir);

				for (int y = 0; y < ShipSize; y++)
				{
					// 적함이 배치될 Area들에 적함 배치(포인터 연결)
					Areas[randomY + y][randomX]->Ship = ship;
				}

				break;
			}

			// else
			// 배치 불가능하면 다시 배치가능한 곳을 찾을 때까지 while문 반복
		}
	}
	
}

/// <summary>
/// 해당 좌표에 배치가능한 방향을 리턴
/// </summary>
/// <param name="InX">좌표 X</param>
/// <param name="InY">좌표 Y</param>
/// <param name="ShipSize">적함 크기</param>
/// <returns>배치가능한 방향</returns>
SpawnDir SeaField::SelectSpawnDir(int InX, int InY, int ShipSize)
{
	// x,y 좌표에 ShipSize 의 전함이 배치가능한지 확인해서 배치할 방향 리턴
	SpawnDir dir = SpawnDir::CannotBeDeployed;
	
	// 가로방향 먼저 확인
	bool bCanSpawnHorizontal = true;	// true로 초기화 해서 확인 후 불가능한 지점이 오면 false로 전환하고 중단
	for (int x = 0; x < ShipSize; x++)
	{
		// 맵 크기를 벗어나거나 이미 해당 위치에 적함이 존재하면
		if (InX + ShipSize >= SeaFieldWidthSize || Areas[InY][InX + x]->IsShip() == true)
		{
			// 가로로 배치 불가능
			bCanSpawnHorizontal = false;
			break;
		}
	}

	// 세로방향 확인
	bool bCanSpawnVertical = true;	// true로 초기화 해서 확인 후 불가능한 지점이 오면 false로 전환하고 중단
	for (int y = 0; y < ShipSize; y++)
	{
		// 맵 크기를 벗어나거나 이미 해당 위치에 적함이 존재하면
		if (InY + ShipSize >= SeaFieldHeightSize || Areas[InY + y][InX]->IsShip() == true)
		{
			// 가로로 배치 불가능
			bCanSpawnVertical = false;
			break;
		}
	}

	// 가로,세로 둘다 배치 가능하면 랜덤방향 설정
	if (bCanSpawnHorizontal == true && bCanSpawnVertical == true)
	{
		dir = static_cast<SpawnDir>(GetRandomRange(static_cast<int>(SpawnDir::Horizontal), static_cast<int>(SpawnDir::Vertical)));
	}

	// 가로만 가능하면
	else if (bCanSpawnHorizontal)
	{
		dir = SpawnDir::Horizontal;
	}

	// 세로만 가능하면
	else if (bCanSpawnVertical)
	{
		dir = SpawnDir::Vertical;
	}
	
	/// 배치 방향 리턴
	return dir;
}

Area::Area()
{
	Ship = nullptr;
	bHitted = false;
}

Area::~Area()
{
	if (Ship)
	{
		delete Ship;
		Ship = nullptr;
	}
}


void Area::Initialize()
{
	Ship = nullptr;
	bHitted = false;
}