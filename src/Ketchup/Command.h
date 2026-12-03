#ifndef COMMAND_H
#define COMMAND_H

class Command
{
public:

	Command() = default;
	Command(const Command&) = delete;
	Command& operator = (const Command&) = delete;
	virtual ~Command() {};

	////////////////////////////////////////////////////////////////////////////////////////////////////
	/// <summary>	Executes this command's behavior. </summary>
	///
	/// <remarks>	Haru, 3/19/2023. </remarks>
	////////////////////////////////////////////////////////////////////////////////////////////////////
	virtual void Execute() {};

};

#endif
