#ifndef ReportScene_H
#define ReportScene_H

#include "Scene.h"
#include "PlaythroughData.h"

class ReportScene : public Scene
{
public:

	ReportScene() = default;
	ReportScene(const ReportScene&) = delete;
	ReportScene& operator = (const ReportScene&) = delete;
	virtual ~ReportScene();

	void SetPlaythroughData(PlaythroughData data, std::string mapName);

protected:

	std::string m_mapName;
	PlaythroughData m_data;

private:

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Initializes this scene. Called by the SceneManager when setting up the Scene. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Init() override {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Ends this scene. Called by the SceneManager when cleaning up the Scene. To be overridden by the user. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void End() override {};

};

#endif
