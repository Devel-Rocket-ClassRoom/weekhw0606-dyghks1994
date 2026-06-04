#include "SeaField.h"


SeaField::SeaField()
	: Areas(nullptr)
	, SeaFieldWidthSize(0)
	, SeaFieldHeightSize(0)
{
}

SeaField::~SeaField()
{
	// Areas 해제
}

void SeaField::Initialize()
{
	SeaFieldWidthSize = 10;
	SeaFieldHeightSize = 10;

	if (Areas == nullptr)
	{
		Areas = new Area[SeaFieldWidthSize * SeaFieldHeightSize];
	}
}


Area* SeaField::GetArea(const int InX, const int InY) const
{
	return Areas + (InX * SeaFieldWidthSize + InY);
}
