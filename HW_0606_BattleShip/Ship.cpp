#include "SeaField.h"
#include "Ship.h"



Ship::Ship(Pos InPosition, int InLife, Area* (*InAreas)[10], SpawnDir inDir)
	: Position(InPosition)
	, Life(InLife)
	, ShipSize(InLife)
	, Areas(nullptr)
{
	Areas = new Area*[InLife];	// Life(크기)만큼 연결한 사이즈 할당

	switch (inDir)
	{
		// 가로방향 배치 경우
		case SpawnDir::Horizontal:
		{
			for (int x = 0; x < Life; x++)
			{
				Areas[x] = InAreas[Position.y][Position.x + x];
			}
			break;
		}

		// 세로방향 배치 경우
		case SpawnDir::Vertical:
		{
			for (int y = 0; y < Life; y++)
			{
				Areas[y] = InAreas[Position.y + y][Position.x];
			}
			break;
		}
	}

}

Ship::~Ship()
{
	if (Areas)
	{
		for (int i = 0; i < ShipSize; i++)
		{
			if (Areas[i])
			{
				Areas[i]->Ship = nullptr;
			}
		}
		delete[] Areas; // 포인터를 담았던 배열 공간만 해제
		Areas = nullptr;
	}
}

