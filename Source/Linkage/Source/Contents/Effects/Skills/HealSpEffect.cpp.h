#pragma once

#include <list>
#include <vector>

class CParticle;
class CSpriteParticle;

extern template std::vector<CParticle*>::~vector();
template __forceinline void std::list<CSpriteParticle*>::push_back(CSpriteParticle* const&);
template __forceinline std::_List_node<CSpriteParticle*, void*>* std::list<CSpriteParticle*>::_Emplace<CSpriteParticle* const&>(std::_List_node<CSpriteParticle*, void*>* const, CSpriteParticle* const&);
