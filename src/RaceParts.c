#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 8
#define CATS 5

typedef struct { const char *name; const char *cat; int price; int qty; } Product;
static Product products[] = {
 {"SLICK TIRES","TIRES",120,0},{"RALLY TIRES","TIRES",95,0},
 {"GT BODY","BODY",250,0},{"DRIFT BODY","BODY",220,0},
 {"RACING DECAL","STICKERS",35,0},{"FLAME DECAL","STICKERS",40,0},
 {"BRUSH MOTOR","MOTOR",180,0},{"PRO MOTOR","MOTOR",320,0},
 {"GEAR SET","OTHER",65,0},{"SUSPENSION","OTHER",110,0}
};
static const char *categories[] = {"ALL","TIRES","BODY","STICKERS","MOTOR","OTHER"};
static int category=0, page=0, cart=0;
static SDL_Window *win; static SDL_Renderer *ren; static int W=420,H=780;

/* Compact 5x7 bitmap font for basic uppercase text and numbers. */
static const unsigned char glyphs[36][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{28,18,17,17,17,18,28},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
static void color(int r,int g,int b){SDL_SetRenderDrawColor(ren,r,g,b,255);} 
static void rect(int x,int y,int w,int h,int r,int g,int b){color(r,g,b);SDL_Rect q={x,y,w,h};SDL_RenderFillRect(ren,&q);} 
static void drawText(const char *s,int x,int y,int scale,int r,int g,int b){color(r,g,b); for(;*s;s++,x+=6*scale){char c=(char)toupper((unsigned char)*s); if(c==' '||c=='-'||c=='.'){if(c=='-')rect(x,y+3*scale,4*scale,scale,r,g,b);continue;} int idx=(c>='A'&&c<='Z')?c-'A':(c>='0'&&c<='9')?26+c-'0':-1; if(idx<0)continue; for(int row=0;row<7;row++)for(int col=0;col<5;col++)if(glyphs[idx][row]&(1<<(4-col)))rect(x+col*scale,y+row*scale,scale,scale,r,g,b);}}
static int visible[10],vcount;
static void buildVisible(){vcount=0;for(int i=0;i<10;i++)if(category==0||strcmp(products[i].cat,categories[category])==0)visible[vcount++]=i;}
static void render(){SDL_GetWindowSize(win,&W,&H); if(W<1)W=420;if(H<1)H=780;rect(0,0,W,H,15,18,24);rect(0,0,W,80,25,29,38);drawText("RACEPARTS",20,22,3,255,112,35);drawText("BUILD YOUR RACING MACHINE",20,55,1,210,215,220);
 int y=94; rect(12,y,W-24,38,40,44,55); drawText("CAT: TAP TO FILTER",22,y+13,1,235,235,235); y+=48;
 int tabW=(W-20)/3; for(int i=0;i<6;i++){int tx=10+(i%3)*tabW,ty=y+(i/3)*34;rect(tx+2,ty,tabW-5,30,(category==i)?200:48,(category==i)?75:54,(category==i)?35:64);drawText(categories[i],tx+9,ty+11,1,245,245,245);} y+=78;
 buildVisible(); int rowH=54; for(int n=0;n<vcount&&n<5;n++){int p=visible[n], ry=y+n*rowH;rect(12,ry,W-24,48,33,38,47);drawText(products[p].name,20,ry+8,1,235,235,240);char price[40];sprintf(price,"$%d",products[p].price);drawText(price,20,ry+28,1,255,140,55);rect(W-120,ry+8,32,32,60,70,82);drawText("-",W-110,ry+19,2,255,255,255);rect(W-78,ry+8,32,32,190,82,35);drawText("+",W-68,ry+19,2,255,255,255);char q[8];sprintf(q,"%d",products[p].qty);drawText(q,W-38,ry+20,1,255,255,255);}
 int bottom=H-102;rect(0,bottom,W,102,25,29,38);char total[64];int sum=0;for(int i=0;i<10;i++)sum+=products[i].qty*products[i].price;sprintf(total,"CART %d ITEMS  TOTAL $%d",cart,sum);drawText(total,16,bottom+14,1,245,245,245);rect(12,bottom+38,W-24,48,220,92,35);drawText("TAP HERE TO CHECKOUT",W/2-80,bottom+56,1,255,255,255);
 SDL_RenderPresent(ren);}
static void handleTap(int x,int y){int catY=94+48;if(y>=catY&&y<catY+68){int col=x/(W/3);int row=(y-catY)/34;int idx=row*3+col;if(idx>=0&&idx<6){category=idx;page=0;render();}return;}int listY=catY+78;for(int n=0;n<vcount&&n<5;n++){int ry=listY+n*54;if(y>=ry&&y<ry+48){int p=visible[n];if(x>W-82){products[p].qty++;cart++;}else if(x>W-125){if(products[p].qty>0){products[p].qty--;cart--;}}render();return;}}
 if(y>H-102){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,"RaceParts Checkout","Your selected parts are shown in the cart total. Checkout demo: review selections before placing order.",win);}}
int main(int argc,char **argv){if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)!=0)return 1;win=SDL_CreateWindow("RaceParts",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,420,780,SDL_WINDOW_FULLSCREEN);ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);if(!ren)ren=SDL_CreateRenderer(win,-1,0);SDL_Event e;int running=1;render();while(running){while(SDL_WaitEvent(&e)){if(e.type==SDL_QUIT)running=0;if(e.type==SDL_FINGERDOWN){int x=(int)(e.tfinger.x*W),y=(int)(e.tfinger.y*H);handleTap(x,y);}if(e.type==SDL_MOUSEBUTTONDOWN)handleTap(e.button.x,e.button.y);if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_ESCAPE)running=0;}render();}SDL_DestroyRenderer(ren);SDL_DestroyWindow(win);SDL_Quit();return 0;}
