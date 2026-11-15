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
    if(g.index!=0 || g.stream_count!=1 || g.attempts!=3) return 5;
    g.playing=0; notepractice::tick(g,1000000,60);
    if(g.index!=0 || g.stream_count!=1) return 6;
    // A timed attempt stays visible until its interval ends.
    notepractice::reset(g); g.playing=1;
    const unsigned bad=g.notes[0]==53?54:53;
    notepractice::note(g,bad,60);
    if(g.index!=0 || !g.correct || g.played[0]!=bad) return 23;
    notepractice::tick(g,1000000,60);
    notepractice::note(g,g.notes[0],60);
    if(g.index!=0 || !g.correct || g.played[0]!=g.notes[0]) return 24;
    notepractice::tick(g,1000000,60);
    if(g.index!=0 || g.stream_count!=2 || g.played[0]!=255) return 25;
    for(unsigned i=0;i<8;++i) notepractice::note(g,g.notes[g.index],0);
    for(unsigned i=0;i<8;++i) if(g.played[i]!=255) return 26;
    notepractice::reset(g);
    for(unsigned mode=0;mode<=3;++mode) {
        notepractice::configure(g,53,76,mode);
        unsigned accidentals=0, total=0, flats=0, sharps=0;
        for(unsigned bar=0;bar<3000;++bar) {
            notepractice::new_bar(g);
            for(unsigned i=0;i<8;++i) {
                if(g.notes[i]<53 || g.notes[i]>76) return 7;
                const bool black=notepractice::black_key(g.notes[i]);
                const bool flat=(g.flat_bits>>i)&1u;
                if(flat && (!black || mode<2)) return 38;
                accidentals += black; flats+=flat; sharps+=black && !flat; ++total;
            }
        }
        const unsigned percent=accidentals*100/total;
        const unsigned target=mode==1 ? 30 : mode==2 ? 55 : 75;
        if((mode==0 && accidentals) || (mode && (percent < target-3 || percent > target+3))) return 8;
        if(mode>=2 && (!flats || !sharps)) return 39;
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
    unsigned jumps[5]={}, repeats[5]={}, motifs[5]={}, level2_thirds=0, level3_thirds=0, level3_fifths=0;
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
                if(difficulty==2) { if(d>5) return 36; if(d==4) ++level3_thirds; if(d==5) ++level3_fifths; }
                if(difficulty==4 && d<7) return 17;
            }
        }
    }
    if(level2_thirds<100 || level2_thirds>1400) return 28;
    if(level3_thirds<=level2_thirds || level3_fifths<50 || level3_fifths>700 || level3_fifths>=level3_thirds) return 37;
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
                                   difficulty==2 ? 5 : difficulty==3 ? 10 : 127;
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
    // The four written values use quarter-note BPM, even across a large tick.
    notepractice::reset(g); g.playing=1;
    const unsigned expected_us[4]={1000000,2000000,4000000,500000};
    for(unsigned length=0;length<4;++length) {
        g.index=0; g.elapsed=0; g.correct=0; g.lengths[0]=static_cast<opxy::u8>(length);
        if(notepractice::note_us(g,60)!=expected_us[length]) return 30;
        notepractice::tick(g,expected_us[length]-1,60);
        if(g.index!=0) return 31;
        notepractice::tick(g,1,60);
        if(g.index!=0 || g.stream_count!=length+1) return 32;
    }
    // OFF produces quarters; level 1 favors halves and whole notes are rare.
    unsigned types[4]={};
    g.length_mode=0; notepractice::new_bar(g);
    for(unsigned i=0;i<8;++i) if(g.lengths[i]!=0) return 33;
    g.length_mode=1;
    for(unsigned bar=0;bar<1000;++bar) {
        notepractice::new_bar(g);
        for(unsigned i=0;i<8;++i) ++types[g.lengths[i]];
    }
    if(types[1]<=types[0] || types[2]<100 || types[2]>800 || types[3]) return 34;
    for(unsigned level=2;level<=3;++level) {
        unsigned eighths=0;
        g.length_mode=static_cast<opxy::u8>(level);
        for(unsigned bar=0;bar<300;++bar) {
            notepractice::new_bar(g);
            for(unsigned i=0;i<8;++i) eighths+=g.lengths[i]==3;
        }
        if(eighths<100) return 35;
    }
    // Timed practice slides one note at a time, never replacing the seven
    // notes that were already visible; signatures still change every eight.
    for(unsigned mode=0;mode<=4;++mode) for(unsigned level=0;level<5;++level) {
        notepractice::reset(g);
        notepractice::configure(g,53,76,mode,level);
        g.playing=1;
        for(unsigned step=0;step<96;++step) {
            opxy::u8 old[8];
            for(unsigned i=0;i<8;++i) old[i]=g.notes[i];
            const unsigned prior_signature=g.signature;
            notepractice::tick(g,notepractice::note_us(g,60),60);
            for(unsigned i=0;i<7;++i) if(g.notes[i]!=old[i+1]) return 40;
            if(g.notes[7]<53 || g.notes[7]>76 || g.index!=0) return 41;
            if(mode==4) {
                if((step+1)%8==0 && g.signature==prior_signature) return 42;
                for(unsigned i=0;i<8;++i)
                    if(!notepractice::in_signature(g.notes[i],g.signature)) return 43;
            }
        }
    }
    // Timed practice accepts several upcoming notes, even incorrect ones.
    notepractice::reset(g); notepractice::range(g,53,53); g.playing=1;
    notepractice::note(g,53,60);
    notepractice::note(g,54,60);
    notepractice::note(g,53,60);
    if(g.score!=2 || g.attempts!=3 || g.grades[0]!=4 || g.grades[1]!=1 ||
       g.grades[2]!=1 || g.played[1]!=54 || g.played[2]!=53) return 44;
    notepractice::tick(g,1000000,60);
    if(g.grades[0]!=1 || g.played[0]!=54 || !g.correct) return 45;
    notepractice::reset(g); notepractice::range(g,53,53); g.playing=1;
    g.elapsed=200000; notepractice::note(g,53,60);
    if(g.grades[0]!=2 || g.score!=1) return 46;
    notepractice::reset(g); notepractice::range(g,53,53); g.playing=1;
    g.elapsed=80000; notepractice::note(g,53,60);
    if(g.grades[0]!=3) return 47;
    g.elapsed=880000; notepractice::note(g,53,60);
    if(g.grades[1]!=3) return 48;
    g.elapsed=980000; notepractice::note(g,53,60);
    if(g.grades[2]!=1) return 49;
    // When the current note has left the visible staff it is counted once
    // as missed, and the next input belongs to the next visible note.
    for(unsigned mode=0;mode<=4;mode+=4) {
        notepractice::reset(g); notepractice::configure(g,53,76,mode,0); g.playing=1;
        g.notes[0]=53; g.notes[1]=55; g.lengths[0]=0;
        notepractice::tick(g,mode==4 ? 200000 : 400000,60);
        if(!g.correct || g.attempts!=1 || g.played[0]!=255) return 50;
        notepractice::note(g,55,60);
        if(g.attempts!=2 || g.score!=1 || g.played[0]!=255 || g.played[1]!=55) return 51;
        notepractice::tick(g,mode==4 ? 800000 : 600000,60);
        if(g.attempts!=2 || g.played[0]!=55 || !g.correct) return 52;
    }
    std::puts("PASS game rules, accidentals and difficulty"); return 0;
}
