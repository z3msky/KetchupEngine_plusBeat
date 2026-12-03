#ifndef Track_H
#define Track_H

#include <AzulCore.h>
#include <vector>
#include "Entity.h"

class Track : public Entity
{
public:

	enum class TrackID {
		SIMULATOR_1
	};

	struct TrackPoint
	{
		Vect left;
		Vect center;
		Vect right;
		Vect direction;
		float angle = 0;
	};

	using PathData = std::vector<TrackPoint>;

	Track();
	Track(const Track&) = delete;
	Track& operator = (const Track&) = delete;
	~Track();

	void BuildTrack(TrackID id);
	void push_back(Vect pos);
	void GenerateMesh();

private:

	float m_width = 200;

	Model* p_mesh;
	GraphicsObject_TextureLight* p_gObj;

	void privCalcDirection();
	void privCalcAngle();
	void privCalcTrackEdges();

	void EnterScene() override;
	void ExitScene() override;
	void Update() override;
	void Draw() override;

	PathData m_data;

};

#endif