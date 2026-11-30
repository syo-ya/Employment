#pragma once
#include "../../StageObject.h"

class CollisionAABB;

// è∞ÉNÉâÉX
class SpeedUp : public StageObject
{
public:
	SpeedUp() = default;
	virtual ~SpeedUp();

	void Start() override;
	void Fin() override;
	StageObject* Clone() override;
};
