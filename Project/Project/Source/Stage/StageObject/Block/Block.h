#pragma once
#include "../StageObject.h"

class CollisionAABB;

class Block : public StageObject
{
public:
	Block() = default;
	virtual ~Block();

	void Start() override;
	void Fin() override;
	StageObject* Clone() override;
};
