#include "game.hpp"
#include <opxy/track_control.hpp>
namespace notepractice {
struct ControlState { Game game; };
inline unsigned destination(opxy::i32 word) { return word<0 ? 0u : (static_cast<unsigned>(word)>>16)*9u/32768u; }
inline void control_reset(ControlState& s) { reset(s.game); }
inline void control(ControlState& s, const opxy::control::Input& in, opxy::control::Overlay& out) {
    Game& g=s.game; const opxy::i32* p=in.values[in.track];
    const unsigned tempo=(p[0] < 0 ? 0u : static_cast<unsigned>(p[0]) >> 16)*180u/32767u;
    const unsigned low=53u+(p[2] < 0 ? 0u : static_cast<unsigned>(p[2]) >> 16)*23u/32767u;
    const unsigned high=53u+(p[3] < 0 ? 0u : static_cast<unsigned>(p[3]) >> 16)*23u/32767u;
    const unsigned mode=(p[1] < 0 ? 0u : static_cast<unsigned>(p[1]) >> 16)*5u/32768u;
    const unsigned difficulty=(p[5] < 0 ? 0u : static_cast<unsigned>(p[5]) >> 16)*5u/32768u;
    configure(g,low,high,mode,difficulty); if(in.page_key==1)g.playing=!g.playing;
    bool advanced=false;
    for(unsigned i=0;i<in.note_count && i<opxy::control::input_note_capacity;++i) {
        if(!in.notes[i].pressed) continue;
        const unsigned before=g.index;
        note(g,in.notes[i].pitch,tempo);
        if(g.index!=before) advanced=true;
    }
    // Elapsed time precedes these input events; don't charge it to the next note.
    tick(g,advanced ? 0 : in.elapsed_us,tempo);
    // Pack each played pitch into five bits: four in word 3 and its high bit
    // in the corresponding displayed note byte. 31 means unanswered.
    for(unsigned i=0;i<8;++i) {
        const unsigned played=g.played[i]>=53 && g.played[i]<=76 ? g.played[i]-53 : 31;
        const unsigned note_byte=(g.notes[i]&127u) | ((played&16u)<<3);
        out.display[i/4] |= static_cast<opxy::i32>(static_cast<opxy::u32>(note_byte) << ((i%4)*8));
        out.display[3] |= static_cast<opxy::i32>(static_cast<opxy::u32>(played&15u) << (i*4));
    }
    out.display[2]=static_cast<opxy::i32>(g.index | (g.playing<<8) | (static_cast<unsigned>(g.signature)<<9) | (static_cast<unsigned>(g.mode)<<13) | (static_cast<unsigned>(g.correct)<<24) | (destination(p[4])<<25));
}
}
