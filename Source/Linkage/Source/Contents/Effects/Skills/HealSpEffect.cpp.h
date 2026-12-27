#pragma once

#include <list>
#include <vector>

class CParticle;
class CSpriteParticle;

extern template std::vector<CParticle*>::~vector();
template void std::list<CSpriteParticle*>::push_back(CSpriteParticle* const&);
template std::_List_node<CSpriteParticle*, void*>* std::list<CSpriteParticle*>::_Emplace<CSpriteParticle* const&>(std::_List_node<CSpriteParticle*, void*>* const, CSpriteParticle* const&);
