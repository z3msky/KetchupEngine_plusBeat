#include "VisualizerCommandFactory.h"
#include "ShowBSphereCommand.h"
#include "ShowAABBCommand.h"
#include "ShowOBBCommand.h"
#include "ShowPointCommand.h"
#include "ShowPipeCommand.h"

VisualizerCommandFactory::~VisualizerCommandFactory()
{
	for each (VisualizerCommand * c in m_bsCmdActive) delete c;
	for each (VisualizerCommand * c in m_bsCmdPool) delete c;
	for each (VisualizerCommand * c in m_aabbCmdActive) delete c;
	for each (VisualizerCommand * c in m_aabbCmdPool) delete c;
	for each (VisualizerCommand * c in m_obbCmdActive) delete c;
	for each (VisualizerCommand * c in m_obbCmdPool) delete c;
	for each (VisualizerCommand * c in m_pntCmdActive) delete c;
	for each (VisualizerCommand * c in m_pntCmdPool) delete c;
	for each (VisualizerCommand * c in m_pipeCmdActive) delete c;
	for each (VisualizerCommand * c in m_pipeCmdPool) delete c;
}

ShowBSphereCommand* VisualizerCommandFactory::GetShowBSphere(const BSphere& bs, const Vect& col)
{
	ShowBSphereCommand* out;
	if (m_bsCmdPool.size())
	{
		out = m_bsCmdPool.front();
		m_bsCmdPool.pop_front();
	}
	else
	{
		out = new ShowBSphereCommand();
	}

	out->SetBSphere(bs);
	out->SetColor(col);

	m_bsCmdActive.push_back(out);

	return out;
}

void VisualizerCommandFactory::Recycle(ShowBSphereCommand* c)
{
	m_bsCmdActive.remove(c);
	m_bsCmdPool.push_back(c);
}

ShowAABBCommand* VisualizerCommandFactory::GetShowAABB(const Vect& min, const Vect& max, const Vect& col)
{
	ShowAABBCommand* out;
	if (m_aabbCmdPool.size())
	{
		out = m_aabbCmdPool.front();
		m_bsCmdPool.pop_front();
	}
	else
	{
		out = new ShowAABBCommand();
	}

	out->SetAABB(min, max);
	out->SetColor(col);

	m_aabbCmdActive.push_back(out);

	return out;
}

void VisualizerCommandFactory::Recycle(ShowAABBCommand* c)
{
	m_aabbCmdActive.remove(c);
	m_aabbCmdPool.push_back(c);
}

ShowOBBCommand* VisualizerCommandFactory::GetShowOBB(const OBB& obb, const Vect& col)
{
	ShowOBBCommand* out;
	if (m_aabbCmdPool.size())
	{
		out = m_obbCmdPool.front();
		m_bsCmdPool.pop_front();
	}
	else
	{
		out = new ShowOBBCommand();
	}

	out->SetOBB(obb);
	out->SetColor(col);

	m_obbCmdActive.push_back(out);

	return out;
}

void VisualizerCommandFactory::Recycle(ShowOBBCommand* c)
{
	m_obbCmdActive.remove(c);
	m_obbCmdPool.push_back(c);
}

ShowPointCommand* VisualizerCommandFactory::GetShowPoint(const Vect& pos, float rad, const Vect& col)
{
	ShowPointCommand* out;
	if (m_bsCmdPool.size())
	{
		out = m_pntCmdPool.front();
		m_pntCmdPool.pop_front();
	}
	else
	{
		out = new ShowPointCommand();
	}

	out->SetPosRadius(pos, rad);
	out->SetColor(col);

	m_pntCmdActive.push_back(out);

	return out;
}

void VisualizerCommandFactory::Recycle(ShowPointCommand* c)
{
	m_pntCmdActive.remove(c);
	m_pntCmdPool.push_back(c);
}

ShowPipeCommand* VisualizerCommandFactory::GetShowPipe(const Vect& pos1, const Vect& pos2, float rad, const Vect& col)
{
	ShowPipeCommand* out;
	if (m_bsCmdPool.size())
	{
		out = m_pipeCmdPool.front();
		m_pipeCmdPool.pop_front();
	}
	else
	{
		out = new ShowPipeCommand();
	}

	out->SetPosRadius(pos1, pos2, rad);
	out->SetColor(col);

	m_pipeCmdActive.push_back(out);

	return out;
}

void VisualizerCommandFactory::Recycle(ShowPipeCommand* c)
{
	m_pipeCmdActive.remove(c);
	m_pipeCmdPool.push_back(c);
}