#include "Player.h"
#include "../Input//Input.h"
#include "../MyMath/MyMath.h"
#include "../Collision/CollisionManager.h"
#include "../Collision/CollisionAABB.h"
#include "../Collision/CollisionSphere.h"
#include "../Stage/StageObject/StageObject.h"
#include "../Camera/Camera.h"
#include "../Scene/SceneManager.h"
#include "../FPS/FPS.h"

constexpr float ROTATION_SPEED = 0.1f;
constexpr float JUMP_POW = 0.4f;
constexpr float GRAVITY = 0.02f;
constexpr float ANIMATION_SPEED = 0.5f;
constexpr float STAGE_ROOL_COOLTIME = 2.0f;
constexpr float PLAYER_HEIGHT = 3.0f;
constexpr float ITEM_TIME = 10.0f;
constexpr float SPEEDCHANGE_DEFAULT = 1.0f;
constexpr float SPEEDCHANGE_UP = 2.0f;
constexpr float SPEEDCHANGE_DOWN = 0.5f;

// コンストラクタ
Player::Player()
{
	// コンストラクタではメンバ変数を0初期化するくらい
	// ややこしい処理はしないこと
	m_Handle = 0;
	m_AnimationAttachIndex = 0;
	m_AnimationTotalTime = 0.0f;
	m_AnimationNowTime = 0.0f;
	m_IsLoopAnimation = false;
	m_NowAnimation = PLAYER_ANIMATION_JUMP;
	m_Pos = VGet(0.0f, 0.0f, 0.0f);
	m_Rot = VGet(0.0f, 0.0f, 0.0f);
	m_Scale = VGet(0.0f, 0.0f, 0.0f);
	m_Move = VGet(0.0, 0.0f, 0.0f);
	m_PrevPos = VGet(0.0, 0.0f, 0.0f);
	m_AABB = nullptr;
	m_SphereCollision = nullptr;
	m_IsGoal = false;
	StageRoll = 1;
	StageRollTimer = 0;
}

// デストラクタ
Player::~Player()
{
	// 終了処理を呼べば削除した時の後始末忘れを防げる
	Fin();
}

// 初期化
void Player::Init()
{
}

// ロード
void Player::Load()
{
	// 3Dモデルをロードする
	m_Handle = MV1LoadModel("Data/Player/Player.x");
}

// 開始
void Player::Start()
{
	// 移動量を初期化
	m_Move = VGet(0.0, 0.0f, 0.0f);

	// AABBの当たり判定を設定
	m_AABB = CollisionManager::GetInstance()->CreateAABB();
	m_AABB->SetTargetPos(&m_Pos);
	m_AABB->SetLocalPos(VGet(0.0f, 0.0f, 0.0f));
	m_AABB->SetSize(VGet(2.3f, 2.3f, 2.3f));

	// ゴールフラグを折る
	m_IsGoal = false;

	StageRollTimer = 0;
}

// ステップ
void Player::Step()
{
	if (GetStageCameraFlg() == 1)
	{
		if (StageRoll == 1)
		{
			m_Move = VGet(0.0, m_Move.y, 0.0f);

			m_Move.y -= GRAVITY;

			if (Input::IsInputKey(KEY_LEFT))
			{
				m_Move.x = -MoveSpeed;
			}
			if (Input::IsInputKey(KEY_RIGHT))
			{
				m_Move.x = MoveSpeed;
			}

			if (Input::IsTriggerKey(KEY_SPACE) && !jumpFlg)
			{
				m_Move.y = JUMP_POW;
				jumpFlg = true;
			}
		}
		if (StageRoll == 2)
		{
			m_Move = VGet(m_Move.x, 0.0f, 0.0f);

			m_Move.x += GRAVITY;

			if (Input::IsInputKey(KEY_LEFT))
			{
				m_Move.y = -MoveSpeed;
			}
			if (Input::IsInputKey(KEY_RIGHT))
			{
				m_Move.y = MoveSpeed;
			}

			if (Input::IsTriggerKey(KEY_SPACE) && !jumpFlg)
			{
				m_Move.x = -JUMP_POW;
				jumpFlg = true;
			}
		}
		if (StageRoll == 3)
		{
			m_Move = VGet(0.0, m_Move.y, 0.0f);

			m_Move.y += GRAVITY;

			if (Input::IsInputKey(KEY_LEFT))
			{
				m_Move.x = MoveSpeed;
			}
			if (Input::IsInputKey(KEY_RIGHT))
			{
				m_Move.x = -MoveSpeed;
			}

			if (Input::IsTriggerKey(KEY_SPACE) && !jumpFlg)
			{
				m_Move.y = -JUMP_POW;
				jumpFlg = true;
			}
		}
		if (StageRoll == 4)
		{
			m_Move = VGet(m_Move.x, 0.0f, 0.0f);

			m_Move.x -= GRAVITY;

			if (Input::IsInputKey(KEY_LEFT))
			{
				m_Move.y = MoveSpeed;
			}
			if (Input::IsInputKey(KEY_RIGHT))
			{
				m_Move.y = -MoveSpeed;
			}

			if (Input::IsTriggerKey(KEY_SPACE) && !jumpFlg)
			{
				m_Move.x = JUMP_POW;
				jumpFlg = true;
			}
		}
	}
	else
	{
		m_Move = VGet(0.0f, 0.0f, 0.0f);
	}

	m_Move.z = MoveSpeed;

	if (Input::IsTriggerKey(KEY_D) && GetStageCameraFlg() == 1 && StageRollFlg)
	{
		StageRollTimer = STAGE_ROOL_COOLTIME;

		StageRollFlg = false;

		if (StageRoll == 4)
		{
			StageRoll = 1;
		}
		else
		{
			StageRoll++;
		}
	}
	if (Input::IsTriggerKey(KEY_A) && GetStageCameraFlg() == 1 && StageRollFlg)
	{
		StageRollTimer = STAGE_ROOL_COOLTIME;

		StageRollFlg = false;

		if (StageRoll == 1)
		{
			StageRoll = 4;
		}
		else
		{
			StageRoll--;
		}
	}

	PlayAnimation(PLAYER_ANIMATION_RUN, true);

	Player::ItemEffect();

	// 移動前の座標を記録
	m_PrevPos = m_Pos;

	// 移動量を反映
	m_Pos = MyMath::VecAdd(m_Pos, m_Move);
}

void Player::Update()
{
	m_Rot.z = GetRoll();

	if (StageRollTimer > 0)
	{
		StageRollTimer -= 1 / GetFPS();
	}

	if (StageRollTimer <= 0 && !StageRollFlg)
	{
		StageRollTimer = 0.0f;
		StageRollFlg = true;
	}

	// プレイヤーの高さ
	float height = PLAYER_HEIGHT; // 実際のプレイヤーの高さに変更

	// 足元からモデル中心までのベクトル
	VECTOR offset = VGet(
		0.0f,
		height / 2.0f,
		0.0f
	);

	// Z軸回転
	VECTOR rotatedOffset = VGet(
		-sinf(m_Rot.z) * offset.y,
		cosf(m_Rot.z) * offset.y,
		0.0f
	);

	// 回転後も足元(m_Pos)が同じ位置になるようにする
	VECTOR modelPos = VSub(m_Pos, rotatedOffset);

	MV1SetPosition(m_Handle, modelPos);
	MV1SetRotationXYZ(m_Handle, m_Rot);
	MV1SetScale(m_Handle, m_Scale);

	UpdateAnimation();

	if (m_Pos.z - GetCameraPosZ() > 5.0f && m_Pos.z - GetCameraPosZ() < 15)
	{
		MoveSpeed = 0.25f * SpeedChange;
	}

	if (m_Pos.z - GetCameraPosZ() >= 15)
	{
		MoveSpeed = 0.2f * SpeedChange;
	}

	if (m_Pos.z - GetCameraPosZ() <= 5.0f)
	{
		SceneManager::GetInstance()->ChangeScene(GAMEOVER);
	}

}

// 描画
void Player::Draw()
{
	// 3Dモデルを描画する
	MV1DrawModel(m_Handle);

	// 座標を描画する
	DrawFormatString(0, 0, GetColor(255, 255, 255), "座標[%f, %f, %f]", m_Pos.x, m_Pos.y, m_Pos.z);

	// 回転値を描画する
	DrawFormatString(0, 20, GetColor(255, 255, 255), "%f", m_Pos.z - GetCameraPosZ());

	DrawFormatString(
		0,
		40,
		GetColor(255, 255, 255),
		"AnimTime: %f / %f",
		m_AnimationNowTime,
		m_AnimationTotalTime
	);

	DrawFormatString(0, 100, GetColor(255, 255, 255), "%d", itemFlg);
	DrawFormatString(0, 120, GetColor(255, 255, 255), "%f", SpeedUpTimer);
	DrawFormatString(0, 140, GetColor(255, 255, 255), "%f", SpeedDownTimer);
	DrawFormatString(0, 180, GetColor(255, 255, 255), "%f", StageRollTimer);

}

// 終了
void Player::Fin()
{
	// モデルをメモリから削除
	MV1DeleteModel(m_Handle);
}

void Player::CheckHitStageObjects(const std::vector<StageObject*> objects)
{
	// 移動前の座標に戻す
	m_Pos = m_PrevPos;

	// X軸だけ移動させて当たり判定
	m_Pos.x += m_Move.x;
	for (auto obj : objects)
	{
		const CollisionAABB* objAABB = obj->GetAABB();
		if (!objAABB) continue;

		if (m_AABB->CheckAABB(objAABB))
		{
			if (obj->GetID() != 3 && obj->GetID() != 4)
			{
				m_Pos.x = m_PrevPos.x;
				m_Move.x = 0.0f;// 着地
				if (StageRoll == 2 || StageRoll == 4)
				{
					jumpFlg = false;
				}
			}
			else if (obj->GetID() == 3)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
			else if (obj->GetID() == 4)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
		}
	}

	// Y軸だけ移動させて当たり判定
	m_Pos.y += m_Move.y;
	for (auto obj : objects)
	{
		const CollisionAABB* objAABB = obj->GetAABB();
		if (!objAABB) continue;

		if (m_AABB->CheckAABB(objAABB))
		{
			if (obj->GetID() != 3 && obj->GetID() != 4)
			{
				m_Pos.y = m_PrevPos.y;
				m_Move.y = 0.0f;// 着地
				if (StageRoll == 1 || StageRoll == 3)
				{
					jumpFlg = false;
				}
			}
			else if (obj->GetID() == 3)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
			else if (obj->GetID() == 4)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
		}
	}

	// Z軸だけ移動させて当たり判定
	m_Pos.z += m_Move.z;
	for (auto obj : objects)
	{
		const CollisionAABB* objAABB = obj->GetAABB();
		if (!objAABB) continue;

		if (m_AABB->CheckAABB(objAABB))
		{
			if (obj->GetID() != 3 && obj->GetID() != 4)
			{
				m_Pos.z = m_PrevPos.z;
			}
			else if (obj->GetID() == 3)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
			else if (obj->GetID() == 4)
			{
				Player::ItemGet(obj->GetID(), obj);
			}
		}
	}
}

void Player::ItemGet(int ID,StageObject* obj)
{
	if (ID == 3)
	{
		itemFlg = 1;
		SpeedUpTimer += ITEM_TIME;
		SpeedDownTimer = 0;
		obj->Fin();
	}
	if (ID == 4)
	{
		itemFlg = 2;
		SpeedDownTimer += ITEM_TIME;
		SpeedUpTimer = 0;
		obj->Fin();
	}
}

void Player::ItemEffect()
{
	if (itemFlg == 1)
	{
		SpeedUpTimer -= 1 / GetFPS();

		SpeedChange = SPEEDCHANGE_UP;

		if (SpeedUpTimer <= 0.0f)
		{
			SpeedUpTimer = 0.0f;
			SpeedChange = SPEEDCHANGE_DEFAULT;
			itemFlg = 0;
		}
	}
	if (itemFlg == 2)
	{
		SpeedDownTimer -= 1 / GetFPS();

		SpeedChange = SPEEDCHANGE_DOWN;

		if (SpeedDownTimer <= 0.0f)
		{
			SpeedDownTimer = 0.0f;
			SpeedChange = SPEEDCHANGE_DEFAULT;
			itemFlg = 0;
		}
	}
}

void Player::HitGoal()
{
	m_IsGoal = true;
}

void Player::PlayAnimation(PlayerAnimationType anim, bool isLoop)
{
	// 再生中のアニメーションで呼ばれた場合は何もしない
	if (anim == m_NowAnimation) return;

	// 再生していたアニメーションはデタッチする
	MV1DetachAnim(m_Handle, m_AnimationAttachIndex);

	// アニメーションをアタッチする
	m_AnimationAttachIndex = MV1AttachAnim(m_Handle, anim);

	// アニメーションのトータル時間を取得
	m_AnimationTotalTime = MV1GetAttachAnimTotalTime(m_Handle, m_AnimationAttachIndex);

	// 現在の再生時間を0にする
	m_AnimationNowTime = 0.0f;

	// ループ設定
	m_IsLoopAnimation = isLoop;

	// 再生中のアニメーション設定
	m_NowAnimation = anim;
}

// アニメーションを更新する
void Player::UpdateAnimation()
{
	// アニメーションの再生時間を設定
	MV1SetAttachAnimTime(m_Handle, m_AnimationAttachIndex, m_AnimationNowTime);

	// 再生時間を進める
	m_AnimationNowTime += ANIMATION_SPEED;

	// 末尾まで再生したか
	if (m_AnimationNowTime >= m_AnimationTotalTime)
	{
		// ループ設定なら冒頭へ戻す
		if (m_IsLoopAnimation)
		{
			m_AnimationNowTime = 0.0f;
		}
		// ループでなければ末尾で止める
		else
		{
			m_AnimationNowTime = m_AnimationTotalTime;
		}
	}
}