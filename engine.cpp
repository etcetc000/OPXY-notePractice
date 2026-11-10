#include "core.h"
namespace notepractice {
inline void initialize(Voice& v,Shared&,opxy::u32){v.phase=0;}
inline void start(Voice&,Shared&,opxy::u32){}
inline void destroy(Voice&,Shared&,opxy::u32){}
inline void render(Voice&,Shared&,opxy::u32,opxy::Output out,opxy::Parameters,opxy::Pitch){for(unsigned i=0;i<opxy::block_frames;++i)out[i]=0;}
}
