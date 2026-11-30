#pragma once
#include "DxLib.h"

class CollisionAABB;

class StageObject
{
public:
	StageObject();
	virtual ~StageObject();

	virtual void Start();
	void Load(const char* fileName);
	void Update();
	void Draw();
	virtual void Fin();
	virtual StageObject* Clone() = 0;

	CollisionAABB* GetAABB() const { return m_AABB; }

	int GetID() { return m_id; }

	void SetTransform(VECTOR pos, VECTOR rot, VECTOR scale) { m_Pos = pos; m_Rot = rot; m_Scale = scale; }

protected:
	int m_Handle;
	VECTOR m_Pos;
	VECTOR m_Rot;
	VECTOR m_Scale;
	CollisionAABB* m_AABB;	// “–‚½‚è”»’è
	int m_id;
};
