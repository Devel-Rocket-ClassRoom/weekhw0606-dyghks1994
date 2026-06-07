#pragma once

enum class SpawnDir
{
	CannotBeDeployed = 0,
	Horizontal = 1,
	Vertical = 2
};

struct Pos
{
	int x;
	int y;
};


class Area;

class Ship
{
public:
	Ship(Pos InPosition, int InLife, Area* (*InAreas)[10], SpawnDir inDir);
	~Ship();

	inline Pos GetPosition() const { return Position; }
	inline int GetLife() const { return Life; }
	inline bool IsDead() const { return Life <= 0; }

	inline void Hit() { Life--; }
	

private:
	Pos Position;	// 배치 시작 좌표
	Area** Areas;	// 배치되는 Area 영역들
	int Life;
	int ShipSize;
};

