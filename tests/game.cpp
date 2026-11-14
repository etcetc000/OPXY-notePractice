#include "../game.hpp"
#include <cstdio>
int main() {
    notepractice::Game g; notepractice::reset(g);
    for(unsigned i=0;i<8;++i) if(g.notes[i]<53||g.notes[i]>76) return 1;
    g.playing=1; const unsigned expected=g.notes[0];
    const unsigned incorrect=expected==53?54:53;
    notepractice::note(g,incorrect,0);
    if(g.attempts!=1 || g.score || g.played[0]!=incorrect || g.index!=1) return 2;
    const unsigned second=g.notes[1];
    notepractice::note(g,second,0);
    if(g.attempts!=2 || g.score!=1 || g.index!=2 || g.played[0]!=incorrect || g.played[1]!=second) return 3;
    notepractice::range(g,60,60);
    for(unsigned i=0;i<8;++i) if(g.notes[i]!=60) return 4;
    notepractice::tick(g,1000000,60);
    if(g.index!=1 || g.attempts!=3) return 5;
    g.playing=0; notepractice::tick(g,1000000,60);
    if(g.index!=1) return 6;
    // A wrong note advances even at a nonzero tempo; feedback survives until
    // a new bar, while a correct timed note remains until its interval ends.
    notepractice::reset(g); g.playing=1;
    const unsigned bad=g.notes[0]==53?54:53;
    notepractice::note(g,bad,60);
    if(g.index!=1 || g.played[0]!=bad) return 23;
    notepractice::note(g,g.notes[1],60);
    if(g.index!=1 || !g.correct || g.played[1]!=g.notes[1]) return 24;
    notepractice::tick(g,1000000,60);
    if(g.index!=2 || g.played[0]!=bad || g.played[1]!=g.notes[1]) return 25;
    for(unsigned i=2;i<8;++i) notepractice::note(g,g.notes[g.index],0);
    for(unsigned i=0;i<8;++i) if(g.played[i]!=255) return 26;
    notepractice::reset(g);
    for(unsigned mode=0;mode<=3;++mode) {
        notepractice::configure(g,53,76,mode);
        unsigned accidentals=0, total=0;
        for(unsigned bar=0;bar<3000;++bar) {
            notepractice::new_bar(g);
            for(unsigned i=0;i<8;++i) {
                if(g.notes[i]<53 || g.notes[i]>76) return 7;
                accidentals += notepractice::black_key(g.notes[i]); ++total;
            }
        }
        const unsigned percent=accidentals*100/total;
        if((mode==0 && accidentals) || (mode && (percent < mode*20-3 || percent > mode*20+3))) return 8;
    }
    notepractice::configure(g,53,76,4);
    unsigned seen=0;
    for(unsigned bar=0;bar<2000;++bar) {
        const unsigned previous=g.signature;
        notepractice::new_bar(g);
        if(g.signature==previous || g.signature>=12) return 9;
        seen |= 1u<<g.signature;
        for(unsigned i=0;i<8;++i) if(!notepractice::in_signature(g.notes[i],g.signature)) return 10;
    }
    if(seen!=0xfffu) return 11;
    g.playing=1;
    const unsigned previous=g.signature;
    for(unsigned i=0;i<8;++i) notepractice::note(g,g.notes[g.index],0);
    if(g.index!=0 || g.signature==previous) return 15;
    notepractice::configure(g,54,54,0);
    if(g.valid) return 12;
    notepractice::configure(g,54,54,2);
    if(!g.valid || g.notes[0]!=54) return 13;
    notepractice::configure(g,54,54,4);
    for(unsigned bar=0;bar<100;++bar) {
        notepractice::new_bar(g);
        if(!g.valid || g.notes[0]!=54 || !notepractice::in_signature(54,g.signature)) return 14;
    }
    unsigned jumps[5]={}, repeats[5]={}, motifs[5]={}, level2_thirds=0;
    for(unsigned difficulty=0;difficulty<5;++difficulty) {
        notepractice::reset(g);
        notepractice::configure(g,53,76,0,difficulty);
        for(unsigned bar=0;bar<2000;++bar) {
            notepractice::new_bar(g);
            if(g.notes[0]==g.notes[2]) ++motifs[difficulty];
            for(unsigned i=1;i<8;++i) {
                const unsigned d=notepractice::distance(g.notes[i],g.notes[i-1]);
                jumps[difficulty]+=d;
                repeats[difficulty]+=(d==0);
                if(difficulty==0 && d>3) return 16;
                if(difficulty==1) { if(d>4) return 27; if(d==4) ++level2_thirds; }
                if(difficulty==4 && d<7) return 17;
            }
        }
    }
    if(level2_thirds<100 || level2_thirds>1400) return 28;
    if(jumps[4]<=jumps[0]*3 || repeats[4]>=repeats[0]) return 18;
    for(unsigned i=1;i<5;++i) if(jumps[i]<=jumps[i-1]) return 21;
    for(unsigned difficulty=1;difficulty<=3;++difficulty)
        if(motifs[difficulty]<400) return 19;
    notepractice::configure(g,53,76,0,0);
    for(unsigned bar=0;bar<1000;++bar) {
        const unsigned last=g.notes[7]; g.index=7; notepractice::next(g);
        if(notepractice::distance(last,g.notes[0])>3) return 22;
    }
    // Different ranges and accidental modes must remain playable at every level.
    for(unsigned mode=0;mode<=4;++mode) for(unsigned difficulty=0;difficulty<5;++difficulty) {
        notepractice::configure(g,60,64,mode,difficulty);
        for(unsigned bar=0;bar<100;++bar) {
            notepractice::new_bar(g);
            for(unsigned i=0;i<8;++i) {
                const unsigned p=g.notes[i];
                if(p<60 || p>64 || (!mode && notepractice::black_key(p)) ||
                   (mode==4 && !notepractice::in_signature(p,g.signature))) return 20;
            }
        }
    }
    // Follow generated bars as playback does, including runs crossing a bar.
    for(unsigned mode=0;mode<=4;++mode) for(unsigned difficulty=0;difficulty<5;++difficulty)
      for(unsigned width=0;width<=8;++width) {
        notepractice::reset(g);
        notepractice::configure(g,60,60+width,mode,difficulty);
        unsigned last=255, run=0;
        for(unsigned bar=0;bar<150;++bar) {
          for(unsigned i=0;i<8;++i) {
            const unsigned p=g.notes[i];
            run=p==last ? run+1 : 1; last=p;
            if(run>3) {
              const unsigned limit=difficulty==0 ? 3 : difficulty==1 ? 4 :
                                   difficulty==2 ? 7 : difficulty==3 ? 10 : 127;
              for(unsigned q=g.low;q<=g.high;++q) {
                const bool allowed=mode==4 ? notepractice::in_signature(q,g.signature) :
                                   mode!=0 || !notepractice::black_key(q);
                if(allowed && q!=p && notepractice::distance(q,p)<=limit) return 29;
              }
            }
          }
          g.index=7; notepractice::next(g);
        }
      }
    std::puts("PASS game rules, accidentals and difficulty"); return 0;
}
