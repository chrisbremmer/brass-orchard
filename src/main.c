// Brass Orchard
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
typedef uint8_t U;
typedef int16_t I;
#define C RGB
#define INK C(3,3,7)
#define MILK C(31,30,23)
#define GOLD C(31,22,6)
#define RED C(31,7,6)
#define SKY C(9,29,29)
#define LEAF C(9,18,11)
#define PINE C(4,10,10)
const palette_color_t bg[]={
 INK,C(9,8,13),GOLD,MILK,
 C(5,12,11),C(6,14,12),C(10,17,11),C(20,24,12),
 INK,PINE,LEAF,C(22,26,11),
 INK,C(13,6,9),RED,GOLD,
 INK,C(10,7,11),C(18,12,10),GOLD,
 C(6,6,12),C(8,8,14),C(10,10,16),C(14,13,20),
 INK,C(5,10,12),SKY,MILK,
 INK,C(9,8,13),RED,RED};
const palette_color_t sp[]={
 INK,INK,SKY,MILK, INK,INK,RED,GOLD, INK,INK,C(21,12,6),MILK,
 INK,INK,GOLD,MILK, INK,RED,GOLD,MILK, INK,SKY,MILK,MILK,
 INK,MILK,MILK,MILK, INK,INK,C(21,9,30),MILK};
const U letters[][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,19,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
 {4,4,4,4,4,0,4},{0,4,8,31,8,4,0},{0,4,2,31,2,4,0},
 {4,14,21,4,4,4,4},{4,4,4,4,21,14,4},{0,10,31,31,14,4,0}
};
const char * const art[]={
 "0000000000000000000000000000000000000000000000000000000000000000",
 "0111111011111111111111111110111100000000111111111111111111111110",
 "0000000000000000000000000000000000000000000000000000000000000000",
 "0000000000000000000000200020020000012100000000000000000000000000",
 "0000000000000000000011000000010000000000000000000110000000000000",
 "0000021003232100023220120122012300102232012212201232110022100021",
 "0110021032111120232222201223221201221212011101100100001000000000",
 "0000010000001200001111000123321001232210012222100011110000000000",
 "1111111123333332122222210101101001011010010110101101101122222222",
 "0001100000122100012332101233332112222221013333100131131001311310",
 "0111111022222222131313112323222201111110010330100103301001000010",
 "0001110000111110011222210123322112233322123333331223332201122211",
 "0000000000000000000000000000000001000100122222101111111100000000",
 "0010010001011010012332101123321101211210122112210121121001000010",
 "0003000000030000002320003333333020232000000300000003000000000000",
 "0000000000133100013333100133331000133100000000000000000000000000",
 "0000000000000000002222001333333100222200000000000000000000000000",
 "0003000000333000033333003333333000333000003330000033300000000000",
 "0000000000033300003222300321112303211123032111230032223000033300",
 "0000100000012200001233100123310012331000133100001110000011000000"
};
const char hero[]=
"0000000011000000"
"0001100121000000"
"0012211210111100"
"0001122111222100"
"0000112222111000"
"0001223333221000"
"0012233222222100"
"0012221111111100"
"0112211131131100"
"0011111131131100"
"0123221111111000"
"1221122222211100"
"1101331333123100"
"0001111222111000"
"0001221112210000"
"0001111011110000";
const char hog[]=
"0011000110000000"
"0012110121011100"
"0001221121122100"
"0111222222221000"
"1222133122222100"
"1211322312111100"
"1213211211331100"
"0113211211111110"
"0111322311222210"
"0122133121231313"
"0122211223122133"
"0012222223333331"
"0011111111111110"
"0012210001221000"
"0013110001311000"
"0011100001110000";
U data[16],frame,pressed,keys,old,n,room,hp,gear,fruit,clear,dead,done,intro;
U wave,vertical,tick,phase,cd,swing,ifr,freeze,burst,combo,face,alive,rammed;
I x,y,bx,by,tx,ty,fx,fy;
I ex[4],ey[4];
U shell[4];
void tile(U id,const char *p,U stride){
 U i,j,l,h,v;
 for(i=0;i!=8;i++){
  l=h=0;
  for(j=0;j!=8;j++){v=p[j];l=l*2+(v&1);h=h*2+((v>>1)&1);}
  data[i*2]=l;data[i*2+1]=h;p+=stride;
 }
 set_bkg_data(id,1,data);set_sprite_data(id,1,data);
}
void load(void){
 U i,j;
 set_bkg_palette(0,8,bg);set_sprite_palette(0,8,sp);
 for(i=0;i<20;i++)tile(i,art[i],8);
 for(i=0;i<4;i++){
  j=(i&1)*8+(i>>1)*128;
  tile(20+i,hero+j,16);tile(24+i,hog+j,16);
 }
 for(i=0;i<35;i++){
  for(j=0;j<7;j++)data[j*2]=data[j*2+1]=letters[i][j]<<2;
  data[14]=data[15]=0;set_bkg_data(32+i,1,data);
 }
}
U glyph(char c){
 if(c>='A')return 32+c-'A';
 if(c>='1'&&c<='3')return 58+c-'1';
 if(c=='!')return 61;
 if(c=='<')return 62;
 if(c=='>')return 63;
 if(c=='^')return 64;
 if(c=='_')return 65;
 if(c=='*')return 66;
 return 0;
}
void put(U col,U row,U id,U pal){
 VBK_REG=1;set_bkg_tile_xy(col,row,pal);VBK_REG=0;set_bkg_tile_xy(col,row,id);
}
void label(U col,U row,const char *s,U pal){
 while(*s)put(col++,row,glyph(*s++),pal);
}
void line(U row,const char *s,U pal){
 U i=0;while(s[i])i++;
 fill_bkg_rect(0,row,20,1,0);
 label((20-i)/2,row,s,pal);
}
void hint(const char *s,const char *t){line(16,s,4);line(17,t,0);}
void hud(void){
 U i;for(i=0;i<4;i++)put(i,0,i<hp?66:0,7);
 label(5,0,room==0?"BELL TOWN":room==1?"ORCHARD  ":room==2?"CIDER PIT":"IRON KING",0);
 label(15,0,gear?"GOLD":"TIN",4);
}
void map(void){
 U i,j,k;
 DISPLAY_OFF;
 for(j=1;j<=15;j++)for(i=0;i<20;i++){
  k=(i*37+j*13+i*j*3)%17;
  if(j<=2||i==0||i==19||j==15){
   if(room>=2)put(i,j,(i+j)%5?8:7,(i+j)%5?4:3);
   else if(j!=2&&k<4)put(i,j,7,3);
   else put(i,j,j==2?6:5,2);
  }else if(room<2&&(i==1||i==18)&&(j<7||j>11))put(i,j,k<4?7:6,k<4?3:2);
  else put(i,j,k<3?3:k<8?4:2,room>=2?5:1);
 }
 if(!room){
  for(i=3;i<=15;i+=12){put(i,6,9,3);put(i,7,10,4);}
  label(4,3,"BRASS ORCHARD",4);
  label(6,10,"BELL NUN",0);
  label(15,9,"EAST>",4);
 }else if(room==1){
  put(0,9,62,4);put(10,2,64,4);
  if(!fruit)put(2,4,7,3);
 }else if(room==2){put(10,15,65,4);put(19,9,63,4);}
 else put(0,9,62,4);
 hud();DISPLAY_ON;
}
void tone(U pitch,U env){
 NR10_REG=0;NR11_REG=0x81;NR12_REG=env;NR13_REG=pitch;NR14_REG=0x87;
}
void noise(U rate,U env){NR41_REG=0;NR42_REG=env;NR43_REG=rate;NR44_REG=128;}
const U tune[]={44,0,119,0,44,135,119,0,68,0,150,0,119,0,99,0};
void music(void){
 U v;if(frame&15)return;
 v=tune[frame>>4];if(!v)return;
 NR21_REG=128;NR22_REG=0x63;NR23_REG=v;NR24_REG=room>=2?0x85:0x86;
}
I mag(I a){return a<0?-a:a;}
I step(I a){return a<0?-1:a>0?1:0;}
void obj(I a,I b,U id,U pal){
 set_sprite_tile(n,id);set_sprite_prop(n,pal);move_sprite(n++,a+4,b+12);
}
void big(I a,I b,U id,U pal){
 U f=pal&32;
 obj(a-4,b-4,id+(f?1:0),pal);obj(a+4,b-4,id+(f?0:1),pal);
 obj(a-4,b+4,id+(f?3:2),pal);obj(a+4,b+4,id+(f?2:3),pal);
}
const I dx[]={1,0,-1,0},dy[]={0,1,0,-1};
void draw(void){
 U i,j;I a,b,r;
 n=0;
 if(!(ifr&4))big(x,y+((keys&15)&&(frame&8)?1:0),20,(gear?3:0)+(face==2?32:0));
 if(swing){
  r=(gear?36:27)-(swing>7?swing-7:0);
  for(i=0;i<7;i++){
   a=r-mag((I)i-3)*3;b=((I)i-3)*6;
   obj(x+a*dx[face]-b*dy[face],y+a*dy[face]+b*dx[face],i==3?14:15,gear?4:5);
  }
 }else obj(x+dx[face]*10-3*dy[face],y+dy[face]*10+3*dx[face],19,cd?2:3);
 if(room==3&&alive)obj(bx,by-10,17,4);
 if(!room){big(80,62,20,39);if(done)obj(80,46,14,4);}
 if(alive){
  big(bx+(phase==1?(frame&2):0),by+(phase==0?(frame&8?1:0):0),24,phase==1?1:room==3?7:2);
  if(phase<=2){
   for(i=1;i<8;i++){
    j=16*i+(frame&15);
    if(vertical&&j>101)continue;
    if(vertical)obj(tx,j+16,phase==1?15:14,phase==1?4:2);
    else obj(j+16,ty,phase==1?15:14,phase==1?4:2);
   }
   obj(tx,ty-12,phase==1?17:18,phase==1?4:3);
  }else obj(bx,by-13,14,5);
  for(i=0;i<4;i++)if(shell[i])obj(ex[i],ey[i]+((frame+i*4)&8?1:0),shell[i]==1?13:18,shell[i]==1?1:5);
 }
 if(burst){
  r=20-burst;
  for(i=0;i<4;i++)obj(fx+r*dx[i]+r/2*dy[i],fy+r*dy[i]-r/2*dx[i],14,burst&4?4:5);
 }
 while(n<40)hide_sprite(n++);
}
void ready(void){
 if(room==0){
  if(done)hint("OUR BELLS SING","A PLAY AGAIN");
  else if(clear&8)hint("YOU SAVED THE BELL","A RING IT");
  else hint("BRING BACK MY BELL","A TO THE ORCHARD");
 }else if(room==1)hint("< TOWN    PIT ^",fruit?"THE ROOTS HUM":"RED FRUIT HEALS");
 else if(room==2)hint("KING >   ORCHARD _","A GOLDEN SICKLE");
 else hint("BELL RECOVERED","< RETURN TO TOWN");
}
void fight(void){
 U i;
 vertical=room==2||(room==3&&wave==0);
 x=vertical?80:108;y=vertical?92:76;
 face=vertical?3:2;
 bx=vertical?80:18;by=vertical?32:76;tx=x;ty=y;
 rammed=phase=tick=0;alive=room==1?3:4;
 for(i=0;i<4;i++){
  shell[i]=i<alive?1:0;
  ex[i]=vertical?32+i*32:48+(i&1)*10;
  ey[i]=vertical?36+(i&1)*8:room==1?36+39*i:32+26*i;
 }
 hint(vertical?"DODGE LEFT OR RIGHT":"DODGE UP OR DOWN","WAIT FOR LOCK");
}
void enter(U r){
 room=r;phase=dead=cd=swing=ifr=freeze=burst=wave=alive=0;
 x=80;y=94;face=3;
 map();
 if(room&&!(clear&(1<<room)))fight();
 else ready();
 draw();
}
void hurt(void){
 if(ifr||dead)return;
 hp--;hud();noise(0x54,0xf4);ifr=54;freeze=6;
 if(!hp){dead=1;hint("CLOCK STOPPED","A RETRY");}
 else hint("OUCH","KEEP MOVING");
}
void strike(void){
 U i;I a,b,d,w;
 swing=12;cd=gear?23:34;combo=0;
 noise(0x23,0x82);
 for(i=0;i<4;i++)if(shell[i]){
  a=ex[i]-x;b=ey[i]-y;
  d=a*dx[face]+b*dy[face];w=mag(a*dy[face]-b*dx[face]);
  if(d>=-3&&d+w/2<=(gear?44:33)&&w<24){
   if(shell[i]==1){
    noise(0x19,0xb1);tone(11,0x61);
    ex[i]+=step(a)*5;ey[i]+=step(b)*5;
   }else{
    fx=ex[i];fy=ey[i];shell[i]=0;alive--;combo++;
   }
  }
 }
 if(combo){
  freeze=4+combo*2;burst=18;tone(161,0xf4);noise(0x13,0xd3);
  line(16,combo>=4?"FOURFOLD CUT!":combo==3?"TRIPLE CUT!":combo==2?"DOUBLE CUT!":"CLEAN CUT!",6);
  line(17,"*",4);
  if(!alive){
   if(room==3&&!wave){wave=1;phase=4;tick=40;hint("KING TURNS","FINAL CHARGE");}
   else{
    clear|=1<<room;
    if(room==2){gear=1;hud();}
    phase=5;tick=52;
    line(17,room==2?"GOLD SICKLE GET":room==3?"BELL RECOVERED":"PIT OPEN ^",0);
   }
  }
 }
}
void combat(void){
 U i;I a,b;
 tick++;
 if(phase==0){
  if(vertical)bx=tx=x;
  else by=ty=y;
  tx=x;ty=y;
  if((tick&15)==0)tone(tick,0x72);
  if(tick>=(room==1?90:room==2?74:62)){
   phase=1;tick=0;tone(185,0xf3);hint("! LOCK !","MOVE NOW");
  }
 }else if(phase==1){
  if(tick>=(room==3?18:22)){
   rammed=0;phase=2;tick=0;noise(0x37,0xe4);
  }
 }else if(phase==2){
  if(vertical)by+=4;else bx+=4;
  if(mag(x-bx)<14&&mag(y-by)<14){rammed=1;hurt();}
  if(dead)return;
  if((vertical?by>=ty:bx>=tx)){
   phase=3;tick=0;noise(0x42,0xf3);
   if(rammed)hint("TUSKS HIT","TRY AGAIN");else hint("TURN AND CUT","A SICKLE");
  }
 }else if(tick>=(room==3?56:78)){
  phase=tick=0;
  if(vertical)by=32;else bx=18;
  hint("LURE THE SWARM","WAIT FOR LOCK");
 }
 for(i=0;i<4;i++)if(shell[i]){
  a=ex[i];b=ey[i];
  if(!rammed&&phase==2&&mag(a-bx)<(vertical?29:16)&&mag(b-by)<(vertical?16:29)){
   shell[i]=2;
  }
  if(!rammed&&shell[i]==2&&phase>=2){
   ex[i]=bx+(vertical?(i&1?-2:2):((I)i*8-10));
   ey[i]=by+(vertical?((I)i*8-10):(i&1?-2:2));
  }else{
   shell[i]=1;
   if(phase!=1){
    if(!(tick&1)){
     if(vertical||tick%4==0)a+=step(x-a+(vertical?((I)i*9-13):0));
     if(!vertical||tick%4==0)b+=step(y-b+(vertical?0:((I)i*9-13)));
    }
    if(mag(a-x)<9&&mag(b-y)<9)hurt();
    ex[i]=a;ey[i]=b;
   }
  }
 }
}
void play(void){
 if(dead){
  if(pressed&(J_A|J_START)){hp=3+fruit;enter(room);}
  return;
 }
 if(freeze){freeze--;if(freeze==2&&burst)tone(205,0xb3);return;}
 if(burst)burst--;
 if(!alive&&phase>=4&&room){
  if(tick&&!--tick){if(phase==4)fight();else {phase=0;ready();}}
  return;
 }
 if(ifr)ifr--;
 if(cd)cd--;
 if(swing)swing--;
 if(!room&&(pressed&(J_A|J_START))){
  if(done){gear=fruit=clear=done=0;hp=3;enter(1);}
  else if(clear&8){done=1;tone(180,0xf7);ready();}
  else enter(1);
  return;
 }
 if(!swing){
  if(keys&J_RIGHT){face=0;if(x<148)x++;}
  else if(keys&J_LEFT){face=2;if(x>12)x--;}
  else if(keys&J_UP){face=3;if(y>31)y--;}
  else if(keys&J_DOWN){face=1;if(y<114)y++;}
 }
 if(room==1&&!fruit&&x<27&&y<44){
  fruit=1;hp=4;put(2,4,2,1);hud();tone(194,0xd6);hint("HEART FRUIT","FOUR LIVES");
 }
 if(alive)combat();
 if(dead)return;
 if((pressed&J_A)&&!cd&&(!rammed||phase!=2||!alive))strike();
 if(!alive&&phase<4){
  if(room==0&&x==148&&!done)enter(1);
  else if(room==1&&x==12)enter(0);
  else if(room==1&&y==31)enter(2);
  else if(room==2&&y==114)enter(1);
  else if(room==2&&x==148)enter(3);
  else if(room==3&&x==12)enter(2);
 }
}
void main(void){
 DISPLAY_OFF;load();SHOW_BKG;SHOW_SPRITES;
 NR52_REG=128;NR51_REG=255;NR50_REG=119;hp=3;
 DISPLAY_ON;enter(0);
 while(1){
  vsync();frame++;music();
  keys=joypad();pressed=keys&~old;old=keys;
  play();draw();
 }
}
