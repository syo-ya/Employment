#pragma once
#include "../../StageObject.h"

class CollisionAABB;

// è∞ÉNÉâÉX
class SpeedDown : public StageObject
{
public:
	SpeedDown() = default;
	virtual ~SpeedDown();

	void Start() override;
	void Fin() override;
	StageObject* Clone() override;
};
