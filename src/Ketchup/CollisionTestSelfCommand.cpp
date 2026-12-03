#include "CollisionTestSelfCommand.h"
#include "CollisionDispatcherBase.h"
#include "CollidableGroupAttorney.h"
#include "CollidableAttorney.h"
#include "Visualizer.h"
#include "BSphere.h"
#include "KMath.h"

CollisionTestSelfCommand::CollisionTestSelfCommand(CollidableGroup* pGroup, CollisionDispatcherBase* pDispatch)
	: p_group(pGroup), p_dispatch(pDispatch)
{

}

CollisionTestSelfCommand::~CollisionTestSelfCommand()
{
	delete p_dispatch;
}

void CollisionTestSelfCommand::Execute()
{
	const CollidableGroup::CollidableList& cols = CollidableGroupAttorney::Access::GetCollidableList(p_group);

	for (auto first = cols.begin(); first != cols.end(); first++)
	{
		const CollisionVolume& cv1 = CollidableAttorney::Colliders::GetCollisionVolume(*first);
		const BSphere& bs1 = CollidableAttorney::Colliders::GetBSphere(*first);

		for (auto second = std::next(first); second != cols.end(); second++)
		{
			const CollisionVolume& cv2 = CollidableAttorney::Colliders::GetCollisionVolume(*second);
			const BSphere& bs2 = CollidableAttorney::Colliders::GetBSphere(*second);

			/* Collision test per pair of collidables ********************************/
			bool result = false;

			// BSphere test
			if (KMath::Intersect(bs1, bs2))
			{
				//Visualizer::ShowBSphere(bs1, Colors::White);
				//Visualizer::ShowBSphere(bs2, Colors::White);

				// True collision volume test
				result = KMath::Intersect(cv1, cv2);

				//if (result)
				//{
				//	Visualizer::ShowCollisionVolume(cv1, Colors::Red);
				//	Visualizer::ShowCollisionVolume(cv2, Colors::Red);
				//}

			}

			if (result) p_dispatch->TriggerCallbacks(*first, *second);
			/**************************************************************************/

		}
	}
}