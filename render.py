import sys, glob
from PIL import Image, ImageDraw, ImageFont

OUT = sys.argv[1] if len(sys.argv) > 1 else 'preview.png'
_fonts = (glob.glob('/usr/share/fonts/**/DejaVuSansMono.ttf', recursive=True) +
          glob.glob('/usr/share/fonts/**/*Mono*.ttf', recursive=True) +
          glob.glob('C:/Windows/Fonts/consola.ttf') +
          glob.glob('/System/Library/Fonts/Menlo.ttc'))
FONT = _fonts[0] if _fonts else None

S=4
def rgb(c):
    c=int(c); r=(c>>11)&31; g=(c>>5)&63; b=c&31
    return (r*255//31, g*255//63, b*255//31)
frames={}; cur=None
for line in open('frames.txt'):
    line=line.rstrip('\n')
    if line.startswith('FRAME '):
        cur=line[6:]; frames[cur]=[]; continue
    frames[cur].append(line)
def render(cmds):
    im=Image.new('RGB',(128*S,160*S),(0,0,0)); d=ImageDraw.Draw(im)
    for l in cmds:
        p=l.split(' ',6)
        op=p[0]
        if op=='fill': d.rectangle([0,0,128*S,160*S],fill=rgb(p[1]))
        elif op=='px':
            x,y,c=int(p[1]),int(p[2]),p[3]; d.rectangle([x*S,y*S,x*S+S-1,y*S+S-1],fill=rgb(c))
        elif op=='line':
            a,b,c2,e,c=map(int,p[1:6]); d.line([a*S+S//2,b*S+S//2,c2*S+S//2,e*S+S//2],fill=rgb(c),width=S)
        elif op=='rect':
            x,y,w,h,c=map(int,p[1:6]); d.rectangle([x*S,y*S,(x+w)*S-1,(y+h)*S-1],outline=rgb(c),width=S)
        elif op=='frect':
            x,y,w,h,c=map(int,p[1:6]); d.rectangle([x*S,y*S,(x+w)*S-1,(y+h)*S-1],fill=rgb(c))
        elif op=='circ':
            x,y,r,c=map(int,p[1:5]); d.ellipse([(x-r)*S,(y-r)*S,(x+r+1)*S-1,(y+r+1)*S-1],outline=rgb(c),width=S)
        elif op=='fcirc':
            x,y,r,c=map(int,p[1:5]); d.ellipse([(x-r)*S,(y-r)*S,(x+r+1)*S-1,(y+r+1)*S-1],fill=rgb(c))
        elif op=='rrect':
            x,y,w,h,r,c=map(int,p[1:7]); d.rounded_rectangle([x*S,y*S,(x+w)*S-1,(y+h)*S-1],radius=r*S,outline=rgb(c),width=S)
        elif op=='frrect':
            x,y,w,h,r,c=map(int,p[1:7]); d.rounded_rectangle([x*S,y*S,(x+w)*S-1,(y+h)*S-1],radius=r*S,fill=rgb(c))
        elif op in('tri','ftri'):
            parts=l.split(' '); a=list(map(int,parts[1:7])); c=parts[7]
            pts=[(a[0]*S+S//2,a[1]*S+S//2),(a[2]*S+S//2,a[3]*S+S//2),(a[4]*S+S//2,a[5]*S+S//2)]
            d.polygon(pts,fill=rgb(c)) if op=='ftri' else d.polygon(pts,outline=rgb(c))
        elif op=='text':
            parts=l.split(' ',5); x,y,sz,c=int(parts[1]),int(parts[2]),int(parts[3]),parts[4]; t=parts[5]
            f=ImageFont.truetype(FONT, int(6*sz*S/0.602)) if FONT else ImageFont.load_default()
            for i,ch in enumerate(t):
                d.text(((x+i*6*sz)*S,y*S-S),ch,font=f,fill=rgb(c))
    return im
names=list(frames.keys())
cols=4; pad=16
W=cols*(128*S+pad)+pad; rows=(len(names)+cols-1)//cols
H=rows*(160*S+pad+24)+pad
sheet=Image.new('RGB',(W,H),(60,60,70)); d=ImageDraw.Draw(sheet)
f=ImageFont.truetype(FONT,16) if FONT else ImageFont.load_default()
for i,n in enumerate(names):
    r,c=divmod(i,cols); x=pad+c*(128*S+pad); y=pad+r*(160*S+pad+24)
    d.text((x,y),n,font=f,fill=(255,255,255))
    sheet.paste(render(frames[n]),(x,y+22))
sheet.save(OUT)
print(sheet.size)
