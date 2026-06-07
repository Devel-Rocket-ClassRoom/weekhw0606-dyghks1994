#pragma once



struct SeaField;

class BattleShip
{
public:
	BattleShip() = default;
	~BattleShip();

	void Run_BattleShip();
	void Initialize();

	void Attack();

private:
	SeaField* Field;

	int TurnCount;
	int EnemyCount;
};

