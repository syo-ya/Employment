#include "SpeedDown.h"
#include "../../../../Collision/CollisionManager.h"
#include "../../../../Collision/CollisionAABB.h"

void SpeedDown::Start()
{
	m_AABB = CollisionManager::GetInstance()->CreateAABB();
	m_AABB->SetTargetPos(&m_Pos);
	m_AABB->SetSize(VGet(2.0f, 2.0f, 2.0f));
	m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
	m_id = 4;
}

void SpeedDown::Fin()
{
	if (m_AABB != nullptr)
	{
		m_AABB->SetTargetPos(&m_Pos);
		m_AABB->SetSize(VGet(0.0f, 0.0f, 0.0f));
		m_AABB->SetLocalPos(VGet(0.0f, 100.0f, 0.0f));

		m_AABB = nullptr;
	}

	StageObject::Fin();
}

SpeedDown::~SpeedDown()
{
	Fin();
}

StageObject* SpeedDown::Clone()
{
	SpeedDown* clone = new SpeedDown;

	*clone = *this;
	clone->m_Handle = MV1DuplicateModel(m_Handle);

	return clone;
}