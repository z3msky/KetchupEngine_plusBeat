#include "CollisionTestTerrainCommand.h"
#include "CollisionDispatcherBase.h"
#include "CollidableGroupAttorney.h"
#include "CollidableAttorney.h"
#include "CollisionVolume.h"
#include "SceneManager.h"
#include "Terrain.h"
#include "TerrainRect.h"
#include "KMath.h"
#include "Visualizer.h"

CollisionTestTerrainCommand::CollisionTestTerrainCommand(CollidableGroup* pGroup, CollisionDispatcherBase* pDispatch)
	: p_group(pGroup), p_dispatch(pDispatch)
{

}

CollisionTestTerrainCommand::~CollisionTestTerrainCommand()
{
	delete p_dispatch;
}

void CollisionTestTerrainCommand::Execute()
{
	const Terrain* terrain = SceneManager::GetCurrentScene()->GetTerrain();
	const CollidableGroup::CollidableList& collidables = CollidableGroupAttorney::Access::GetCollidableList(p_group);

	for each (Collidable * col in collidables)
	{
		TerrainRect candidates = terrain->CellsUnderBSphere(col->GetBSphere());

		for (TerrainIterator it = candidates.begin(); it != candidates.end(); ++it)
		{
			//it.ShowAABB(Vect(1, 0, 0));
			//Visualizer::ShowCollisionVolume(col->GetCollisionVolume());

			CollisionVolume* aabb =  (CollisionVolume*) &it.GetAABB();
			if (KMath::Intersect(col->GetCollisionVolume(), *aabb))
			{
				//it.ShowAABB(Vect(0, 0, 1));
				p_dispatch->TriggerCallbacks(col);
				break;
			}
		}

	}

}