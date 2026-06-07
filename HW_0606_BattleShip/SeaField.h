#pragma once
#include "Ship.h"

/// <summary>
/// 2차원 맵의 한칸에 해당하는 영역
/// </summary>
struct Area
{
public:
	Ship* Ship;		// 해당 영역에 있는 적함
	bool bHitted;	// 해당 영역이 공격당했는지 저장할 변수

	Area();
	~Area();

	inline bool IsShip() const { return Ship; }
	inline bool IsHitted() const { return bHitted; }

	void Initialize();
};




/// <summary>
/// 게임의 맵이 되는 2차원 지형
/// </summary>
struct SeaField
{
public:
	static const int SeaFieldWidthSize = 10;	// 맵 가로 크기
	static const int SeaFieldHeightSize = 10;	// 맵 세로 크기
	Area* Areas[SeaFieldHeightSize][SeaFieldWidthSize];			// 맵(영역) 포인터

	SeaField();
	~SeaField();

	void Initialize();	// 맵 초기화
	void Release();		// 맵 릴리즈
	Area* GetAreas() const;
	Area* GetArea(const int InX, const int InY) const;

	void PrintSeaField() const;
	void SpawnEnemyShip();
	SpawnDir SelectSpawnDir(int InX, int InY, int ShipSize);

};