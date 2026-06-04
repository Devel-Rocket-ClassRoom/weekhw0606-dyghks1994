#pragma once

struct Ship;

/// <summary>
/// 2차원 맵의 한칸에 해당하는 영역
/// </summary>
struct Area
{
public:
	Ship* Ship;		// 해당 영역에 있는 적함
	bool bHitted;	// 해당 영역이 공격당했는지 저장할 변수

	inline bool IsShip() const { return Ship; }
};


/// <summary>
/// 게임의 맵이 되는 2차원 지형
/// </summary>
struct SeaField
{
public:
	Area* Areas;			// 맵(영역) 포인터
	int SeaFieldWidthSize;	// 맵 가로 크기
	int SeaFieldHeightSize;	// 맵 세로 크기

	SeaField();
	~SeaField();

	void Initialize();	// 맵 초기화
	Area* GetArea(const int InX, const int InY) const;


};