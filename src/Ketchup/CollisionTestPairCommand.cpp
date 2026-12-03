#include "CollisionTestPairCommand.h"
#include "CollisionDispatcherBase.h"
#include "CollidableGroupAttorney.h"
#include "CollidableAttorney.h"
#include "Visualizer.h"
#include "BSphere.h"
#include "AABB.h"
#include "KMath.h"

CollisionTestPairCommand::CollisionTestPairCommand(CollidableGroup* pG1, CollidableGroup* pG2, CollisionDispatcherBase* pDispatch)
	: p_group1(pG1), p_group2(pG2), p_dispatch(pDispatch)
{

}

CollisionTestPairCommand::~CollisionTestPairCommand()
{
	delete p_dispatch;
}

void CollisionTestPairCommand::Execute()
{
	const AABB& gbb1 = CollidableGroupAttorney::Access::GetGroupAABB(p_group1);
	const AABB& gbb2 = CollidableGroupAttorney::Access::GetGroupAABB(p_group2);
	

	if (KMath::Intersect(gbb1, gbb2))
	{
		// G1 and G2 overlap

		//Visualizer::ShowAABB(gbb1, Colors::Red);
		//Visualizer::ShowAABB(gbb2, Colors::Red);

		const CollidableGroup::CollidableList& g1 = CollidableGroupAttorney::Access::GetCollidableList(p_group1);
		const CollidableGroup::CollidableList& g2 = CollidableGroupAttorney::Access::GetCollidableList(p_group2);

		for each (Collidable * c1 in g1)
		{
			const BSphere& bs1 = CollidableAttorney::Colliders::GetBSphere(c1);
			const CollisionVolume& cv1 = CollidableAttorney::Colliders::GetCollisionVolume(c1);

			for each (Collidable * c2 in g2)
			{
				if (KMath::Intersect(bs1, gbb2))
				{
					// c1 touches g2, test with each in g2
					//Visualizer::ShowBSphere(bs1, Colors::White);

					const BSphere& bs2 = CollidableAttorney::Colliders::GetBSphere(c2);
					const CollisionVolume& cv2 = CollidableAttorney::Colliders::GetCollisionVolume(c2);

					if (KMath::Intersect(bs2, gbb1))
					{
						// c2 touches g1, move on to BSphere text
						//Visualizer::ShowBSphere(bs2, Colors::White);

						/* Collision test per pair of collidables ********************************/
						bool result = false;


						if (KMath::Intersect(bs1, bs2))
						{
							// BSpheres touching, move onto real test

							// True collision volume test
							result = KMath::Intersect(cv1, cv2);

							if (result)
							{
								//Visualizer::ShowCollisionVolume(cv1, Colors::Red);
								//Visualizer::ShowCollisionVolume(cv2, Colors::Red);
							}
						}

						if (result) p_dispatch->TriggerCallbacks(c1, c2);
						/**************************************************************************/
					}
				}
				else
				{
					// c1 doesn't touch g2, move on to next
				}

				
			}
		}
	}
	else
	{
		// groups don't touch, quit now.
		//Visualizer::ShowAABB(gbb1, Colors::White);
		//Visualizer::ShowAABB(gbb2, Colors::White);
	}

	
}