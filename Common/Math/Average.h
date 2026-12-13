//===========
// Average.h
//===========

#pragma once


//=======
// Using
//=======

#include "MemoryHelper.h"


//===========
// Namespace
//===========

namespace Math {


//=========
// Average
//=========

template <class value_t, UINT COUNT=8, UINT IGNORE=0>
class Average
{
public:
	// Con-/Destructors
	Average(): m_Count(0), m_Value(0) {}

	// Access
	operator value_t()const { return m_Value; }
	UINT GetCount()const { return m_Count; }
	value_t const* GetValues()const { return m_Values; }

	// Modification
	Average& operator=(value_t Value)
		{
		if(m_Count<COUNT)
			{
			m_Values[m_Count++]=Value;
			}
		else
			{
			MemoryHelper::Move(m_Values, &m_Values[1], (m_Count-1)*sizeof(value_t));
			m_Values[m_Count-1]=Value;
			}
		value_t sorted[COUNT];
		for(UINT u=0; u<m_Count; u++)
			{
			BOOL done=false;
			for(UINT s=0; s<u; s++)
				{
				if(m_Values[u]<sorted[s])
					{
					MemoryHelper::Move(&psorted[s+1], &psorted[s], (u-s-1)*sizeof(value_t));
					sorted[s]=m_Values[u];
					done=true;
					break;
					}
				}
			if(done)
				continue;
			sorted[u]=m_Values[u];
			}
		value_t t=0;
		if(m_Count>IGNORE*2)
			{
			for(UINT u=IGNORE; u<m_Count-IGNORE; u++)
				t+=m_Values[u];
			m_Value=t/(m_Count-IGNORE*2);
			}
		else
			{
			for(UINT u=0; u<m_Count; u++)
				t+=m_Values[u];
			m_Value=t/m_Count;
			}
		return *this;
		}
	VOID Reset() { m_Value=0; m_Count=0; }

private:
	// Common
	UINT m_Count;
	value_t m_Value;
	value_t m_Values[COUNT];
};

}