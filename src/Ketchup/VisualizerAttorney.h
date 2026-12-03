#ifndef VisualizerAttorney_H
#define VisualizerAttorney_H

#include "Visualizer.h"
#include "BSphere.h"

class VisualizerAttorney
{
public:

	class Memory
	{
		friend class Ketchup;
		static void Free() { Visualizer::Free(); };
	};

	class Render
	{
		friend class Scene;
		static void RenderAll() { Visualizer::RenderAll(); };
	};

	class ShowBSphere
	{
		friend class ShowBSphereCommand;
		static void RenderBSphere(const BSphere& s, const Vect& col) { Visualizer::privRenderBSphere(s, col); };
	};

	class ShowAABB
	{
		friend class ShowAABBCommand;
		static void RenderAABB(const Vect& min, const Vect& max, const Vect& col) { Visualizer::privRenderAABB(min, max, col); };
	};

	class ShowOBB
	{
		friend class ShowOBBCommand;
		static void RenderOBB(const OBB& p_obb, const Vect& col) { Visualizer::privRenderOBB(p_obb, col); };
	};

	class ShowPoint
	{
		friend class ShowPointCommand;
		static void RenderPoint(const Vect& pos, float rad, const Vect& col) { Visualizer::privRenderPoint(pos, rad, col); };
	};

	class ShowPipe
	{
		friend class ShowPipeCommand;
		static void RenderPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col) { Visualizer::privRenderPipe(pos1, pos2, rad, col); };
	};
};

#endif
