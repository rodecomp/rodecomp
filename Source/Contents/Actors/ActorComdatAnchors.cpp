template bool std::less<std::string>::operator()(const std::string&, const std::string&) const;
template std::_Tree_find_result<std::_Tree_node<std::pair<const std::string, int>, void*>*> std::map<std::string, int>::_Mybase::_Find_lower_bound<std::string>(const std::string&) const;
template void std::_Destroy_range<std::allocator<SearchStoreResult>>(SearchStoreResult*, SearchStoreResult* const, std::allocator<SearchStoreResult>&) noexcept;


// OFFSET: 0x005BEA30
// FUNCTION: fn_03484
CActorNameCard::CActorNameCard() : groupIconId(0), received(0) {
}

// OFFSET: 0x005BEB40
// FUNCTION: fn_03485
CActorNameCard::~CActorNameCard() = default;

// OFFSET: 0x00B820C0
// FUNCTION: fn_19271
CParticle* CEffectMemoryMgr::Alloc(int type) {
  return this->m_pools[type]->Alloc();
}

// OFFSET: 0x00B82760
// FUNCTION: fn_19279
void CEffectMemoryMgr::Free(int type, CParticle* particle) {
  this->m_pools[type]->Free(particle);
}

