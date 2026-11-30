#pragma once
#include "../StageObject.h"

class CollisionAABB;

// è∞ÉNÉâÉX
class Floor : public StageObject
{
public:
	Floor() = default;
	virtual ~Floor();

	void Start() override;
	void Fin() override;
	StageObject* Clone() override;
};
