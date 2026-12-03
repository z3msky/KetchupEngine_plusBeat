#ifndef VisualizerCommandFactory_H
#define VisualizerCommandFactory_H

#include <AzulCore.h>
#include <list>

class BSphere;
class ShowBSphereCommand;
class AABB;
class ShowAABBCommand;
class OBB;
class ShowOBBCommand;
class ShowPointCommand;
class ShowPipeCommand;

class VisualizerCommandFactory
{
public:

	using BSphereCommandList = std::list<ShowBSphereCommand*>;
	using AABBCommandList = std::list<ShowAABBCommand*>;
	using OBBCommandList = std::list<ShowOBBCommand*>;
	using PointCommandList = std::list<ShowPointCommand*>;
	using PipeCommandList = std::list<ShowPipeCommand*>;

	VisualizerCommandFactory() = default;
	VisualizerCommandFactory(const VisualizerCommandFactory&) = delete;
	VisualizerCommandFactory& operator = (const VisualizerCommandFactory&) = delete;
	~VisualizerCommandFactory();

	ShowBSphereCommand* GetShowBSphere(const BSphere& bs, const Vect& col);
	void Recycle(ShowBSphereCommand* c);

	ShowAABBCommand* GetShowAABB(const Vect& min, const Vect& max, const Vect& col);
	void Recycle(ShowAABBCommand* c);

	ShowOBBCommand* GetShowOBB(const OBB& obb, const Vect& col);
	void Recycle(ShowOBBCommand* c);

	ShowPointCommand* GetShowPoint(const Vect& pos, float rad, const Vect& col);
	void Recycle(ShowPointCommand* c);

	ShowPipeCommand* GetShowPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col);
	void Recycle(ShowPipeCommand* c);

private:

	BSphereCommandList m_bsCmdActive;
	BSphereCommandList m_bsCmdPool;
	AABBCommandList m_aabbCmdActive;
	AABBCommandList m_aabbCmdPool;
	OBBCommandList m_obbCmdActive;
	OBBCommandList m_obbCmdPool;
	PointCommandList m_pntCmdActive;
	PointCommandList m_pntCmdPool;
	PipeCommandList m_pipeCmdActive;
	PipeCommandList m_pipeCmdPool;

};

#endif
