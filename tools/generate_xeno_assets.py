# Blender 4.x procedural asset generator for XENO Engine.
# Run: blender -b --python tools/generate_xeno_assets.py
# Exports self-contained GLB files into android-app/src/main/assets/models/
import bpy, math, os
from mathutils import Vector

ROOT=os.path.abspath(os.path.join(os.path.dirname(__file__),".."))
OUT=os.path.join(ROOT,"android-app","src","main","assets","models")
os.makedirs(OUT,exist_ok=True)

def clear():
    bpy.ops.object.select_all(action='SELECT'); bpy.ops.object.delete(use_global=False)
    for datablocks in (bpy.data.meshes,bpy.data.curves,bpy.data.materials,bpy.data.cameras,bpy.data.lights):
        for d in list(datablocks):
            if d.users==0: datablocks.remove(d)

def mat(name,color,metal=0,rough=.55):
    m=bpy.data.materials.new(name); m.diffuse_color=(*color,1); m.use_nodes=True
    p=m.node_tree.nodes.get("Principled BSDF"); p.inputs["Base Color"].default_value=(*color,1)
    p.inputs["Metallic"].default_value=metal; p.inputs["Roughness"].default_value=rough
    return m

brick=mat("Warm red brick",(0.28,.065,.035)); stone=mat("Weathered pale limestone",(.58,.55,.49))
darkstone=mat("Dark stone trim",(.24,.25,.26)); glass=mat("Reflective blue grey window glass",(.055,.12,.18),.25,.18)
wood=mat("Street cafe wood",(.18,.055,.025)); asphalt=mat("Road asphalt",(.09,.10,.105)); sidewalk=mat("Paving stone",(.32,.30,.27))
leaf=mat("Autumn foliage",(.38,.43,.09)); trunk=mat("Tree bark",(.16,.09,.045))
blue=mat("Sports car metallic blue",(.015,.12,.62),.78,.22); rubber=mat("Tyre rubber",(.018,.02,.022),0,.8)
chrome=mat("Wheel alloy",(.45,.48,.52),.8,.25); white=mat("Headlight",(.85,.9,1),.15,.15)
hoodie=mat("Character light grey hoodie",(.62,.64,.65),0,.82); denim=mat("Blue denim",(.08,.16,.28),0,.8)
skin=mat("Natural skin",(.62,.36,.24),0,.6); hair=mat("Dark brown hair",(.075,.035,.02),0,.5); shoe=mat("Sneaker fabric",(.72,.72,.7),0,.7)

def cube(name,loc,scale,material,bevel=0):
    bpy.ops.mesh.primitive_cube_add(size=1,location=loc); o=bpy.context.object; o.name=name; o.dimensions=scale
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    if material:o.data.materials.append(material)
    if bevel:
        mod=o.modifiers.new("Soft manufactured edges","BEVEL"); mod.width=bevel; mod.segments=3
        o.modifiers.new("Weighted corner normals","WEIGHTED_NORMAL")
    return o
def uv(name,loc,scale,material,seg=20,rings=12):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=seg,ring_count=rings,radius=1,location=loc)
    o=bpy.context.object;o.name=name;o.scale=scale
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    if material:o.data.materials.append(material)
    for p in o.data.polygons:p.use_smooth=True
    return o
def cyl(name,loc,radius,depth,material,vertices=20):
    bpy.ops.mesh.primitive_cylinder_add(vertices=vertices,radius=radius,depth=depth,location=loc)
    o=bpy.context.object;o.name=name
    if material:o.data.materials.append(material)
    bevel=o.modifiers.new("Edge highlights","BEVEL");bevel.width=.025;bevel.segments=2
    o.modifiers.new("Weighted normals","WEIGHTED_NORMAL")
    return o
def window(x,y,z,w,h):
    cube("Stone window surround",(x,y,z),(w+.22,.18,h+.22),stone,.045)
    cube("Window recess",(x,y-.11,z),(w,.06,h),darkstone,.02)
    cube("Glass pane",(x,y-.16,z),(w-.12,.035,h-.12),glass,.015)
    cube("Window vertical mullion",(x,y-.2,z),(.045,.04,h-.1),stone)
    cube("Window horizontal mullion",(x,y-.2,z), (w-.1,.04,.045),stone)
    cube("Sill",(x,y-.25,z-h/2-.08),(w+.3,.32,.12),stone,.04)
def building(x,y,width,depth,height,baseMat):
    cube("Building facade",(x,y,height/2),(width,depth,height),baseMat,.12)
    for z in (1.0,height*.48,height-.55):
        cube("Continuous architectural cornice",(x,y-depth/2-.12,z),(width+.3,.22,.18),stone,.04)
    n=max(2,int(width/1.55))
    for i in range(n):
        wx=x-width/2+(i+.5)*width/n
        window(wx,y-depth/2-.13,2.25,width/n*.62,1.55)
        if height>5:window(wx,y-depth/2-.13,height-2.1,width/n*.62,1.55)
        cube("Pilaster",(x-width/2+i*width/n,y-depth/2-.19,height/2),(.13,.24,height-.4),stone,.025)
def tree(x,y):
    cyl("Tree trunk",(x,y,1.5),.16,3,trunk)
    for i in range(11):
        a=i*2.4; z=2.2+(i%4)*.48
        uv("Dense autumn leaf cluster",(x+math.cos(a)*.65,y+math.sin(a)*.55,z),(.65,.58,.68),leaf,16,10)
def car():
    # Local car at x=0, longitudinal axis Y
    cube("Sports coupe lower chassis",(0,0,.62),(2.05,4.35,.48),blue,.22)
    cube("Sculpted hood",(0,-1.45,.91),(1.92,1.35,.24),blue,.18)
    cube("Rear deck",(0,1.55,.94),(1.9,1.05,.25),blue,.15)
    cube("Cabin body",(0,.05,1.38),(1.55,2.05,.78),blue,.32)
    cube("Panoramic dark windshield",(0,-.66,1.63),(1.42,.055,.56),glass,.12)
    cube("Rear glass",(0,.77,1.63),(1.35,.055,.48),glass,.1)
    for side in (-1,1):
        cube("Side window",(side*.79,.08,1.63),(.045,1.35,.43),glass,.06)
        cube("Door sculpt line",(side*1.02,.25,.83),(.025,1.25,.035),chrome)
        for yy in (-1.45,1.48):
            bpy.ops.mesh.primitive_torus_add(major_radius=.42,minor_radius=.13,major_segments=32,minor_segments=12,location=(side*.94,yy,.52),rotation=(0,math.pi/2,0))
            wheel=bpy.context.object;wheel.name="Rubber tyre";wheel.data.materials.append(rubber)
            cyl("Alloy wheel hub",(side*1.03,yy,.52),.31,.15,chrome,32).rotation_euler[1]=math.pi/2
        cube("LED headlight",(side*.65,-2.18,.88),(.48,.06,.14),white,.06)
        cube("Rear tail lamp",(side*.65,2.18,.88),(.42,.06,.12),mat("Red tail light",(.65,.012,.008),.1,.22),.04)
    cube("Front grille",(0,-2.2,.63),(1.05,.055,.22),darkstone,.08)
    cube("Front splitter",(0,-2.13,.39),(1.7,.2,.08),darkstone,.03)
    cube("Rear spoiler",(0,2.0,1.28),(1.65,.24,.1),blue,.05)
def woman(offset=0,variant=0):
    # Standing game-ready proxy proportions; objects named by body part for later rigging.
    x=offset
    uv("Pelvis",(x,0,1.02),(.28,.18,.23),denim)
    uv("Hoodie torso",(x,0,1.48),(.36,.23,.48),hoodie)
    uv("Hood behind neck",(x,.12,1.83),(.27,.18,.2),hoodie)
    cyl("Neck",(x,0,1.91),.09,.18,skin)
    uv("Detailed head",(x,0,2.12),(.19,.17,.26),skin,32,20)
    uv("Hair cap",(x,.015,2.29),(.205,.18,.16),hair,24,16)
    for side in (-1,1):
        uv("Long hair side lock",(x+side*.17,.025,2.12),(.07,.11,.3),hair)
        uv("Eye",(x+side*.07,-.157,2.16),(.025,.018,.018),darkstone,12,8)
        uv("Sleeve shoulder",(x+side*.34,0,1.7),(.19,.2,.2),hoodie)
        # slightly angled sleeves and palms
        uv("Hoodie arm",(x+side*.48,0,1.47),(.14,.15,.34),hoodie)
        uv("Sleeve cuff",(x+side*.51,0,1.19),(.13,.14,.09),hoodie)
        uv("Hand",(x+side*.53,-.01,1.08),(.09,.07,.13),skin)
        uv("Jeans thigh",(x+side*.16,0,.73),(.16,.17,.34),denim)
        uv("Jeans lower leg",(x+side*.16,0,.35),(.115,.13,.34),denim)
        cube("Sneaker",(x+side*.16,-.07,.08),(.22,.38,.14),shoe,.06)
    cube("Hoodie zipper",(x,-.235,1.48),(.018,.015,.43),darkstone)
def export(name):
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.export_scene.gltf(filepath=os.path.join(OUT,name),export_format='GLB',use_selection=True,export_apply=True)

clear()
# Build city environment in one GLB
cube("Road",(0,0,-.12),(18,42,.24),asphalt)
cube("Brick sidewalk",(4.5,0,.02),(5,42,.18),sidewalk)
cube("Curb",(2.05,0,.12),(.18,42,.22),stone)
for zline in (-8,8):
    cube("Lane marking",(0,zline,.015),(.12,1.5,.025),stone)
for i in range(8):
    yy=-18+i*5
    building(6,yy,4.5,2.3,7.2,brick if i%2 else stone)
    tree(3.2,yy+1.4)
    cyl("Street lamp pole",(2.5,yy,2.4),.055,4.8,darkstone)
    cube("Lamp head",(2.5,yy,4.8),(.5,.18,.12),white,.05)
# benches, planter boxes and cafe furniture
for yy in (-12,-4,4,12):
    cube("Wood bench seat",(3.4,yy,.55),(1.3,.38,.12),wood,.05)
    for xx in (3.0,3.8):cube("Bench leg",(xx,yy,.3),(.08,.34,.5),darkstone)
    cube("Planter",(4.3,yy,.35),(.65,.65,.65),stone,.08)
    uv("Planter foliage",(4.3,yy,.78),(.3,.3,.35),leaf)
export("city_demo.glb")
clear();car();export("sports_car.glb")
clear();woman(-.45,0);woman(.45,1);export("female_characters.glb")
print("XENO GLB assets generated:",OUT)
