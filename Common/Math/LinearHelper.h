//================
// LinearHelper.h
//================

#pragma once


//=======
// Using
//=======

#include "TypeHelper.h"


//===========
// Namespace
//===========

namespace Math {


//===============
// Linear-Helper
//===============

class LinearHelper
{
public:
	// Common
	template <class value_t> static bool Map(value_t const* Xs, value_t const* Ys, SIZE_T Count, value_t X, value_t* Y)
		{
		for(SIZE_T pos=0; pos<Count; pos++)
			{
			if(X<Xs[pos])
				{
				if(pos==0)
					return false;
				value_t dx=Xs[pos]-Xs[pos-1];
				value_t dy=Ys[pos]-Ys[pos-1];
				value_t x=X-Xs[pos-1];
				*Y=Ys[pos-1]+(x*dy)/dx;
				return true;
				}
			}
		return false;
		}
};

}