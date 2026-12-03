#ifndef _Plane
#define _Plane

#include <AzulCore.h>

#include "Colors.h"

class Plane
{

public:

	Plane() = default;
	Plane(const Vect& point, const Vect& normal);
	Plane(const Vect& p1, const Vect& p2, const Vect& p3);
	Plane(const Plane&) = delete;
	Plane& operator = (const Plane&) = delete;
	~Plane() = default;

	void Set(Vect point, Vect normal);
	void Set(Vect p1, Vect p2, Vect p3);
	const Vect& GetPoint() const;
	const Vect& GetNormal() const;

	void Show(const Vect& color = Colors::Orange);

private:

	Vect m_p;
	Vect m_n;

};



#endif _Plane