#ifndef Visualizer_H
#define Visualizer_H

#include <AzulCore.h>
#include <list>

#include "VisualizerCommandFactory.h"
#include "Colors.h"

class CollisionVolume;
class BSphere;
class AABB;
class OBB;
class VisualizerCommand;

class Visualizer
{
public:

	using CommandList = std::list<VisualizerCommand*>;

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw CollisionVolume during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="bs"> 	The CollisionVolume. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowCollisionVolume(const CollisionVolume& vol, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw BSphere during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="bs"> 	The BSphere. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowBSphere(const BSphere& bs, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw AABB during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="aabb"> 	The AABB. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowAABB(const AABB& aabb, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw AABB during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 4/12/2023. </remarks>
	///
	/// <param name="aabb"> 	The AABB. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowAABB(const Vect& min, const Vect& max, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw OBB during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 4/19/2023. </remarks>
	///
	/// <param name="obb"> 	The OBB. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowOBB(const OBB& obb, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw a point during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="pos">	The position of the point. </param>
	/// <param name="rad">	The radius of the p_aabb. </param>
	/// <param name="col">	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowPoint(const Vect& pos, float rad, const Vect& col = m_defaultColor);

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Queues a command to draw a pipe between to points during draw phase of this frame. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	///
	/// <param name="pos1">	The start position. </param>
	/// <param name="pos2">	The end position. </param>
	/// <param name="rad"> 	The radius of the pipe. </param>
	/// <param name="col"> 	(Optional) The color of the wireframe. </param>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	static void ShowPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col = m_defaultColor);

private:

	Visualizer();
	Visualizer(const Visualizer&) = delete;
	Visualizer& operator = (const Visualizer&) = delete;
	virtual ~Visualizer();

	static Visualizer* Instance();
	static void Free();
	static Visualizer* p_instance;

	GraphicsObject_WireframeConstantColor* pGObj_unitSphere;
	GraphicsObject_WireframeConstantColor* pGObj_unitBox;
	static Vect m_defaultColor;

	CommandList m_commands;
	VisualizerCommandFactory m_cmdFac;


	// Attorney Access
	friend class VisualizerAttorney;

	static void RenderAll();

	static void privRenderBSphere(const BSphere& s, const Vect& col);
	static void privRenderAABB(const Vect& min, const Vect& max, const Vect& col);
	static void privRenderOBB(const OBB& obb, const Vect& col);

	static void privRenderPoint(const Vect& pos, float rad, const Vect& col);
	static void privRenderPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col);

};

#endif
