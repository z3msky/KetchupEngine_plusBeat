#ifndef CameraBehavior_H
#define CameraBehavior_H

class CameraController;

class CameraBehavior
{
public:

	CameraBehavior() = delete;
	CameraBehavior(CameraController* con) : p_con(con) {};
	CameraBehavior(const CameraBehavior&) = delete;
	CameraBehavior& operator = (const CameraBehavior&) = delete;
	virtual ~CameraBehavior() {};

	virtual void UpdatePosLookat() {};

protected:

	CameraController* p_con;

};

#endif
