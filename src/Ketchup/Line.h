#ifndef _Line
#define _Line

#include <AzulCore.h>

#include <Colors.h>

class Camera;

class Line
{

public:

	Line() = default;
	Line(const Vect& point, const Vect& vector);
	Line(const Line&) = delete;
	Line& operator = (const Line&) = delete;
	~Line() = default;

	void Set(const Vect& point, const Vect& direction);
	void SetConnectPoints(const Vect& p1, const Vect& p2);
	void SetCameraView(Camera* cam);
	void SetCameraToPointer(Camera* cam);

	const Vect& GetPoint() const;
	const Vect& GetDirection() const;

	void Show(const Vect& color = Colors::Blue);

private:

	Vect m_p;
	Vect m_v;

};



#endif _Line