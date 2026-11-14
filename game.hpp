#pragma once
#include <opxy/types.hpp>
namespace notepractice {
struct Game {
    opxy::u32 seed, elapsed, score, attempts, index, playing;
    opxy::u8 notes[8], played[8], low, high, correct, mode, signature, valid, difficulty;
};
// C, G, D, A, E, B, F-sharp, F, B-flat, E-flat, A-flat, D-flat.
inline int signature_count(unsigned key) {
    static const int counts[12] = {0,1,2,3,4,5,6,-1,-2,-3,-4,-5};
    return counts[key < 12 ? key : 0];
}
inline bool black_key(unsigned pitch) {
    const unsigned pc = pitch % 12;
    return pc==1 || pc==3 || pc==6 || pc==8 || pc==10;
}
static inline bool in_signature(unsigned pitch, unsigned key) {
    // Major-scale pitch classes, indexed by key signature above.
    static const unsigned tonic[12] = {0,7,2,9,4,11,6,5,10,3,8,1};
    const unsigned interval=(pitch + 12 - tonic[key < 12 ? key : 0]) % 12;
    return interval==0 || interval==2 || interval==4 || interval==5 ||
           interval==7 || interval==9 || interval==11;
}
inline unsigned random(Game& g) {
    g.seed=g.seed*1664525u+1013904223u;
    return g.seed >> 8;
}
inline unsigned distance(unsigned a, unsigned b) { return a>b ? a-b : b-a; }
// The game stores key positions in the unshifted F3–E5 input range; octave
// shifts change the written pitch without moving the 24 key positions.
inline unsigned transposed(unsigned key, int octaves) { return static_cast<unsigned>(static_cast<int>(key)+12*octaves); }
inline void new_bar(Game& g, unsigned previous=255) {
    // Preserve the trailing run before this bar overwrites the previous one.
    unsigned run=0;
    if(previous<=127 && g.notes[7]==previous)
        for(unsigned j=8;j>0 && g.notes[j-1]==previous;--j) ++run;
    if(g.mode==4) {
        unsigned keys[12], count=0;
        for(unsigned key=0;key<12;++key) {
            bool fits=false;
            for(unsigned p=g.low;p<=g.high;++p) if(in_signature(p,key)) { fits=true; break; }
            if(fits && key!=g.signature) keys[count++]=key;
        }
        // Every pitch belongs to several keys, even for a one-note range.
        if(count) g.signature=static_cast<opxy::u8>(keys[random(g)%count]);
    } else g.signature=0;
    unsigned natural[24], chromatic[24], allowed[24], nn=0, nc=0, na=0;
    for(unsigned p=g.low;p<=g.high;++p) {
        if(g.mode==4) { if(in_signature(p,g.signature)) {natural[nn++]=p; allowed[na++]=p;} }
        else if(black_key(p)) {chromatic[nc++]=p; if(g.mode) allowed[na++]=p;}
        else {natural[nn++]=p; allowed[na++]=p;}
    }
    g.valid=static_cast<opxy::u8>(nn || (g.mode>0 && g.mode<4 && nc));
    // Middle levels use short, varied four-note motifs. Offsets are scale
    // positions, not semitones, so the current key and range remain in force.
    static const int motifs[3][3][4]={
        {{0,2,0,2},{0,2,3,2},{0,0,2,3}},
        {{0,3,0,4},{0,3,2,4},{0,2,4,2}},
        {{0,4,0,6},{0,4,2,5},{0,3,5,1}}
    };
    unsigned anchor=0, motif=0; int direction=1;
    for(unsigned i=0;i<8;++i) {
        g.played[i]=255;
        if(!g.valid) { g.notes[i]=255; continue; }
        const bool accidental=g.mode>0 && g.mode<4 && nc &&
            (!nn || random(g)%100 < static_cast<unsigned>(g.mode)*20);
        const unsigned* pool=accidental ? chromatic : natural;
        unsigned count=accidental ? nc : nn;
        unsigned before=i ? g.notes[i-1] : previous;
        if(before>127) {
            g.notes[i]=static_cast<opxy::u8>(pool[random(g)%count]);
        } else if(g.difficulty==4) {
            // Prefer a large jump and avoid repeats, with a bounded fallback
            // for a narrow range or a sparse accidental category.
            unsigned candidates[24], n=0, farthest=0;
            for(unsigned j=0;j<count;++j) {
                const unsigned d=distance(pool[j],before);
                if(d>=7) candidates[n++]=pool[j];
                if(d>farthest) farthest=d;
            }
            if(!n) for(unsigned j=0;j<count;++j)
                if(distance(pool[j],before)==farthest) candidates[n++]=pool[j];
            g.notes[i]=static_cast<opxy::u8>(candidates[random(g)%n]);
        } else {
            static const unsigned max_jump[4]={3,3,7,10};
            const unsigned limit=max_jump[g.difficulty];
            unsigned near[24], n=0;
            for(unsigned j=0;j<count;++j) if(distance(pool[j],before)<=limit) near[n++]=pool[j];
            // Difficulty 2 occasionally takes a major-third leap when the
            // selected pitch pool contains one; otherwise keep the small walk.
            unsigned thirds[24], nt=0;
            if(g.difficulty==1) {
                for(unsigned j=0;j<count;++j) if(distance(pool[j],before)==4) thirds[nt++]=pool[j];
            }
            // On easy, preserving a small interval takes precedence over the
            // requested accidental ratio if the selected range is very narrow.
            if(!n && g.difficulty<=1) {
                for(unsigned j=0;j<na;++j) if(distance(allowed[j],before)<=limit) near[n++]=allowed[j];
            }
            if(!n) for(unsigned j=0;j<count;++j) near[n++]=pool[j];
            int target=static_cast<int>(before);
            if(g.difficulty==0) {
                const unsigned walk=random(g)%4;
                target += walk==0 ? 0 : walk==1 ? -2 : 2;
            } else if(i%4) {
                const int chromatic_steps=(g.mode>0 && g.mode<4) ? 2 : 1;
                int wanted=static_cast<int>(anchor)+direction*chromatic_steps*motifs[g.difficulty-1][motif][i%4];
                if(wanted<0) wanted=0;
                if(wanted>=static_cast<int>(na)) wanted=static_cast<int>(na)-1;
                target=static_cast<int>(allowed[wanted]);
            }
            unsigned choices[24]={}, nchoices=0, best=256;
            for(unsigned j=0;j<n;++j) {
                const unsigned d=distance(near[j],static_cast<unsigned>(target<0 ? 0 : target));
                if(d<best) {best=d; nchoices=0;}
                if(d==best) choices[nchoices++]=near[j];
            }
            if(nt && random(g)%10==0) g.notes[i]=static_cast<opxy::u8>(thirds[random(g)%nt]);
            else g.notes[i]=static_cast<opxy::u8>(choices[random(g)%nchoices]);
        }
        // Prefer an alternative within this level's interval limit, even if
        // that means choosing outside this note's accidental category.
        if(run>=3 && g.notes[i]==before) {
            const unsigned limit=g.difficulty==0 ? 3 : g.difficulty==1 ? 4 :
                                 g.difficulty==2 ? 7 : g.difficulty==3 ? 10 : 127;
            unsigned options[24], noptions=0;
            for(unsigned j=0;j<na;++j)
                if(allowed[j]!=before && distance(allowed[j],before)<=limit) options[noptions++]=allowed[j];
            if(noptions) g.notes[i]=static_cast<opxy::u8>(options[random(g)%noptions]);
        }
        run=g.notes[i]==before ? run+1 : 1;
        if(i%4==0 && g.difficulty>0 && g.difficulty<4) {
            anchor=0;
            for(unsigned j=0;j<na;++j) if(allowed[j]==g.notes[i]) {anchor=j; break;}
            motif=random(g)%3; direction=random(g)%2 ? 1 : -1;
        }
    }
    g.index=0; g.elapsed=0; g.correct=0;
}
inline void reset(Game& g) { g={}; g.seed=1; g.low=53; g.high=76; new_bar(g); }
inline void configure(Game& g, unsigned low, unsigned high, unsigned mode, unsigned difficulty) {
    if(low<53) low=53;
    if(high>76) high=76;
    if(low>high) low=high;
    if(mode>4) mode=4;
    if(difficulty>4) difficulty=4;
    if(g.low!=low || g.high!=high || g.mode!=mode || g.difficulty!=difficulty) {
        g.low=static_cast<opxy::u8>(low); g.high=static_cast<opxy::u8>(high);
        g.mode=static_cast<opxy::u8>(mode); g.difficulty=static_cast<opxy::u8>(difficulty); new_bar(g);
    }
}
inline void configure(Game& g, unsigned low, unsigned high, unsigned mode) { configure(g,low,high,mode,g.difficulty); }
inline void range(Game& g, unsigned low, unsigned high) { configure(g,low,high,g.mode); }
inline void next(Game& g) {g.elapsed=0; g.correct=0; if(++g.index==8)new_bar(g,g.notes[7]);}
inline void note(Game& g, unsigned pitch, unsigned tempo) {
    if(!g.valid || (tempo && !g.playing) || pitch<53 || pitch>76 || g.correct) return;
    ++g.attempts;
    g.played[g.index]=static_cast<opxy::u8>(pitch);
    if(pitch==g.notes[g.index]) {++g.score;g.correct=1; if(!tempo)next(g);}
    else next(g);
}
inline void tick(Game& g, unsigned us, unsigned tempo) {
    if(!g.valid || !g.playing || !tempo)return;
    g.elapsed+=us;
    const unsigned beat=60000000u/tempo;
    while(g.elapsed>=beat) {
        const unsigned rest=g.elapsed-beat;
        if(!g.correct)++g.attempts;
        next(g); g.elapsed=rest;
    }
}
}
