#ifndef PostObstacle_H
#define PostObstacle_H

#include "Obstacle.h"

class PostObstacle : public Obstacle
{
public:

	PostObstacle() = default;
	PostObstacle(const PostObstacle&) = delete;
	PostObstacle& operator = (const PostObstacle&) = delete;
	~PostObstacle() = default;

	void SetupGObj() override;

};

#endif