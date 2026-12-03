#include "VisualizerCommand.h"
#include "Colors.h"

VisualizerCommand::VisualizerCommand()
	: m_color(Colors::Blue)
{

}

void VisualizerCommand::SetColor(Vect col)
{
	m_color = col;
}