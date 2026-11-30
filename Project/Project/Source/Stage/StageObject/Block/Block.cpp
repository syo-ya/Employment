#include "Block.h"
#include "../../../Collision/CollisionManager.h"
#include "../../../Collision/CollisionAABB.h"

void Block::Start()
{
	m_AABB = CollisionManager::GetInstance()->CreateAABB();
	m_AABB->SetTargetPos(&m_Pos);
	m_AABB->SetSize(VGet(3.0f, 3.0f, 3.0f));
	m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
	m_id = 2;
}

void Block::Fin()
{
	StageObject::Fin();
}

Block::~Block()
{
	Fin();
}

StageObject* Block::Clone()
{
	Block* clone = new Block;

	*clone = *this;
	clone->m_Handle = MV1DuplicateModel(m_Handle);

	return clone;
}