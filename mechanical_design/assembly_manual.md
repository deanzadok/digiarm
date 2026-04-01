# DigiArm Assembly Manual

Assembly guide for the DigiArm prosthetic hand. This manual covers printing, assembling, and wiring all mechanical components.

<img src="imgs/6832D60A-42B8-4376-8CB1-28E74A3A9DC2.jpg" alt="Completed DigiArm hand" width="600"/>

*The completed DigiArm hand — a 3D-printed anthropomorphic prosthetic with four independently actuated fingers, an active thumb, a manual splay mechanism, and a dual-axis wrist (ulnar/radial deviation + pronation/supination).*

---

## Overview

The DigiArm hand is assembled in four main steps:

1. **Finger Modules** — Phalanges, bevel gears, motor mount, and cable routing (repeat for 4 fingers)
2. **Thumb Module** — Thumb body, drum, motor, cable tensioner, and placement into the bridge
3. **Wrist** — Dual-axis rotation: ulnar/radial deviation (bridge housing with bevel gears) and pronation/supination (tower housing with planetary gears)
4. **Bringing It All Together** — Route finger cables through the bridge, attach wrist sleeve, assemble splay mechanism, and attach outer cover

---

## Tools and Materials Needed

### Tools
- Nippers / flush cutters
- Soldering iron and solder
- Flat file
- Drill (optional, for cleaning holes)
- Screwdriver (small Phillips/flathead)
- Pliers (needle-nose recommended)
- Hot glue gun (optional, for securing components)

### 3D Printing

All parts were printed using **eSUN PLA+** with tree support (preferably support generated only from the build surface) and normal infill values. The only exceptions are the finger motor mount (`finger_motor_mount.stl`) and its cap (`finger_motor_mount_cap.stl`), which were designed to be printed without any support.

### Materials
- Common filament (1.75 mm) — for use as pivot pins
- **Fishing line** (0.6 mm diameter) — strong nylon fishing line, for cable-driven actuation in fingers and thumb
- Electrical wire — for motor connections
- Hex headless screws M3x4 or M3x5 (M3 = 3 mm thread diameter, x4 = 4 mm length) — for securing pinions to motor shafts and connecting phalanges to motor mounts
- Long screws M4 — for the cable tensioner in each finger's distal phalange (4 total)
- Self-tap screws M2x8
- Machine screws and nuts (various sizes, for splay covers, wrist back cover, and general assembly)
- Small compression spring — for the splay mechanism rack

### Motors (7 total)
- 4x Micro metal gear DC motors (6V, 1:75 gear ratio) — for fingers
- 1x Micro metal gear DC motor (6V, 1:100 gear ratio) — for thumb
- 1x Micro metal gear DC motor (6V, 1:100 gear ratio) — for wrist ulnar/radial deviation
- 1x Micro metal gear DC motor (6V, 1:210 gear ratio) — for wrist pronation/supination

---

## Parts List

All STL files are located in the [`stl_files/`](stl_files/) directory, organized by module.

### Finger Module (per finger — build 4 total)

| Part | STL File | Quantity |
|------|----------|----------|
| Proximal Phalange | `finger/finger_link_proximal.stl` | 1 |
| Middle Phalange | `finger/finger_link_middle.stl` | 1 |
| Distal Phalange | `finger/finger_link_distal.stl` | 1 |
| Bevel Gear | `finger/finger_bevel_gear.stl` | 1 |
| Motor Gear Pinion | `finger/finger_motor_gear_pinion.stl` | 1 |
| Link Gear (thick) | `finger/finger_link_gear_thick.stl` | 3 |
| Link Gear (thin) | `finger/finger_link_gear_thin.stl` | 1 |
| Motor Mount | `finger/finger_motor_mount.stl` | 1 |
| Motor Mount Cap | `finger/finger_motor_mount_cap.stl` | 1 |
| Cable Tensioner | `finger/finger_cable_tensioner.stl` | 1 |

> **Note:** An alternative motor mount without ring gear is also available: `finger/finger_motor_mount_no_ring.stl`

### Thumb Module

| Part | STL File | Quantity |
|------|----------|----------|
| Thumb Body | `thumb/thumb_body.stl` | 1 |
| Thumb Drum | `thumb/thumb_drum.stl` | 1 |
| Thumb Motor Cap | `thumb/thumb_motor_cap.stl` | 1 |

### Splay Mechanism

| Part | STL File | Quantity |
|------|----------|----------|
| Splay Outer Cover | `splay/splay_outer_cover.stl` | 1 |
| Palm Inner Cover | `splay/hand_palm_inner_cover.stl` | 1 |
| Splay Rail | `splay/splay_rail.stl` | 1 |
| Splay Screw Cap | `splay/splay_screw_cap.stl` | 1 |

### Wrist

| Part | STL File | Quantity |
|------|----------|----------|
| Yaw Gears Housing (Bridge) | `wrist/wrist_yaw_gears_housing(bridge).stl` | 1 |
| Roll Gears Housing | `wrist/wrist_roll_gears_housing.stl` | 1 |
| Motors Housing (Tower) | `wrist/wrist_motors_housing(tower).stl` | 1 |
| Yaw Motor Pinion | `wrist/wrist_yaw_motor_pinion.STL` | 1 |
| Roll Motor Pinion | `wrist/wrist_roll_motor_pinion.STL` | 1 |
| Roll Planet Gear | `wrist/wrist_roll_planet_gear.stl` | 3 |
| Sleeve | `wrist/wrist_sleeve.stl` | 1 |
| Back Cover | `wrist/wrist_back_cover.stl` | 1 |
| Cable Caps | `wrist/wrist_cable_caps.stl` | 2 |
| Motor Lock Pin | `wrist/wrist_motor_lock_pin.STL` | 1 |

---

## Step 1: Finger Module

Each finger module consists of three sub-assemblies: (a) the finger linkage (phalanges + gears), (b) the motor chassis, and (c) the final finger assembly with cable routing.

Each finger uses a 6V DC motor with a 1:75 gear ratio that drives a bevel gear, which actuates a fishing line cable connected to the distal phalanx. The relative motion between phalanges is constrained by an embedded gear train, ensuring coordinated flexion movement. The distal phalanx achieves a flexion range of 165° (from 180° full extension to 15° fully closed).

**Repeat this entire step for all four fingers.**

### Parts Layout

Lay out all the printed parts for the four fingers before starting: phalanges (proximal, middle, distal), bevel gears and small pinion gears, and motor mounts with caps. In our build, we used white for the phalanges, brown for the gears, and grey for the motor mounts - but you are free to choose your own colors.

<img src="imgs/66DD4F85-C3CF-4504-8179-D2F2CD62E8C8.jpg" alt="All finger parts laid out" width="600"/>

<img src="imgs/IMG_6164.JPEG" alt="Four sets of finger parts organized" width="600"/>

---

### a) Finger Linkage Assembly

**1.** Start with the proximal phalange. Insert the thick link gears into the gear slots of the proximal phalange.

<img src="imgs/IMG_6154.JPEG" alt="Proximal phalange with gear slot" width="400"/>

**2.** Thread a piece of common filament (1.75 mm) through the holes of the proximal phalange to use as a pivot pin. The filament holds the gears in place. A smaller diameter filament may work better for a snug fit. If the filament does not pass through easily, use a drill to widen the holes before inserting.

<img src="imgs/IMG_6155.JPEG" alt="Filament threaded through proximal phalange" width="400"/>  <img src="imgs/IMG_6156.JPEG" alt="Proximal phalange with filament pin — side view" width="400"/>

**3.** Cut the excess filament with nippers.

<img src="imgs/IMG_6157.JPEG" alt="Cutting excess filament with nippers" width="400"/>

**4.** Use a soldering iron to melt and smooth the cut edges of the filament, and to open or clean any holes as needed.

<img src="imgs/IMG_6158.JPEG" alt="Using soldering iron to smooth filament edges" width="400"/>

**5.** Insert the thick gear (link gear thick) into the proximal phalange on one side, and the thin gear (link gear thin) on the other side. Thread filament through the phalange holes and the gears to hold them in place. Cut and melt the excess filament as before.

**6.** Insert gears into the middle phalange in the same manner — thick gear on one side, thin gear on the other.

**7.** Connect the phalanges together by inserting filament pins through the aligned joint holes: proximal–middle and middle–distal.

<img src="imgs/IMG_6162.JPEG" alt="Two phalanges connected with filament pin" width="400"/>  <img src="imgs/IMG_6163.JPEG" alt="Assembled finger linkage — side view" width="400"/>

**8.** Check that there is a smooth fit between all the gears and joints. Manually bend the finger a few times — hold at the proximal phalange and give a quick short whipping movement. All finger joints should bend together smoothly thanks to the underactuated gear linkage.

---

### b) Motor Chassis Assembly

**1.** Take a micro metal gear DC motor. Note the motor's label for identification (e.g., "75" for 1:75 gear ratio).

<img src="imgs/IMG_6173.JPEG" alt="Motor with pinion gear" width="400"/>

**2.** Fit the motor gear pinion onto the motor's shaft. Insert a hex headless screw M3x4 into the pinion to secure it (screw until the end to create a thread, then unscrew and re-tighten). Make sure the pinion enters perfectly perpendicular to the shaft.

<img src="imgs/IMG_6175.JPEG" alt="Motor with pinion gear attached" width="400"/>

**3.** Before inserting the motor, use pliers to slightly lift the retaining ears on the motor mount. These ears are designed to press against the motor after placement to hold it securely — do not insert the motor yet.

<img src="imgs/IMG_6176.JPEG" alt="Lifting motor mount retaining ears with pliers" width="400"/>

**4.** Thread a long fishing line (0.6 mm nylon) through the bevel gear. Pass the line through the hole from the outside toward the center. Tie a knot at the attachment point to secure it. If the knot does not hold firmly, apply a small amount of hot glue to prevent the line from slipping.

<img src="imgs/IMG_6178.JPEG" alt="Bevel gear closeup" width="400"/>

<img src="imgs/IMG_6179.JPEG" alt="Threading nylon through bevel gear" width="400"/>  <img src="imgs/IMG_6180.JPEG" alt="Nylon thread through bevel gear — multiple strands" width="400"/>

**5.** Place the bevel gear into the motor mount so that it meshes with the motor's pinion gear.

<img src="imgs/IMG_6192.JPEG" alt="Motor mount with bevel gear in place" width="400"/>

<img src="imgs/IMG_6205.JPEG" alt="Motor mount open — showing bevel gear meshing with pinion" width="400"/>

---

### c) Full Finger Module Assembly

**1.** Connect the finger linkage (phalanges) to the motor mount by inserting a hex headless screw through the joint hole at the base of the proximal phalange and the motor mount.

<img src="imgs/IMG_6195.JPEG" alt="Finger connected to motor mount — bevel gear end view" width="400"/>

<img src="imgs/IMG_6194.JPEG" alt="Finger connected to motor mount — screws visible" width="400"/>

**2.** Route the fishing line from the bevel gear through the tunnel holes running along the phalanges (upper and lower channels).

<img src="imgs/IMG_6196.JPEG" alt="Completed finger — flexed position showing cable" width="400"/>  <img src="imgs/IMG_6198.JPEG" alt="Completed finger — extended view" width="400"/>

**3.** Route the fishing line through the small tunnels in the distal phalange so that the lines surround the cable tensioner. This allows you to tie the knot after the tensioner is placed inside.

<img src="imgs/IMG_6201.JPEG" alt="Fishing line routed through distal phalange tunnels" width="400"/>

**4.** Insert a long screw (M4) through the cable tensioner — this is the screw-based tensioning mechanism that can be manually adjusted later to tighten the cable when slack develops over prolonged use.

**5.** Pull the fishing line out through the inner hole of the distal phalange and tie a knot. Apply hot glue on top of the knot to prevent it from sliding. Then stretch the tensioner to pull the line tight. The line must be as stretched as possible to prevent loosening during movement.

<img src="imgs/IMG_6203.JPEG" alt="Fishing line routing through finger — top view" width="400"/>  <img src="imgs/IMG_6204.JPEG" alt="Tensioner screw visible through distal phalange" width="400"/>

**4.** Close the motor mount by attaching the motor mount cap.

<img src="imgs/IMG_6209.JPEG" alt="Completed finger module with cap" width="400"/>

**5.** Connect the motor wires. Route them through the tunnels of the motor chassis toward the back of the hand.

<img src="imgs/IMG_6207.JPEG" alt="Completed finger module — motor mount open showing wiring" width="400"/>

<img src="imgs/IMG_6210.JPEG" alt="Completed finger module — fully closed" width="400"/>

> **Recommendation:** Connect the finger module to a DC power supply at the motor rating. Open and close the finger to test. Make sure there is no excess fishing line — retie if needed. Check the bevel gear mesh and the cable tension.

**Repeat this entire process for all four fingers.**

<img src="imgs/IMG_6248.JPEG" alt="Four completed fingers — closeup" width="600"/>

---

## Step 2: Thumb Module

Unlike the four finger modules, the thumb integrates the motor directly within the thumb link itself — no separate motor base housing is needed. The thumb uses a 6V DC motor with a higher 1:100 gear ratio (compared to 1:75 for the fingers) to reduce actuation speed. The motor drives a tiny spool on the shaft, with fishing line wound around it to enable bidirectional rotation.

The thumb is positioned at 40° relative to the main axis of the hand and achieves a range of motion from -10° (extended slightly beyond palm level) to 90° (fully flexed), providing 100° of total rotation.

### Parts Needed
- Thumb body, thumb drum, thumb motor cap (from `stl_files/thumb/`)
- 1x Micro metal gear DC motor (6V, 1:100 gear ratio)
- Fishing line (0.6 mm)
- Hex headless screw

### Instructions

**1.** Take the thumb motor (labeled, e.g., "100" for 1:100 gear ratio).

<img src="imgs/IMG_6231.JPEG" alt="Thumb motor — 1:100 gear ratio" width="400"/>

**2.** Thread the fishing line through the thumb body. The thumb body has internal tunnels for routing the line — pass it through so that both ends exit where the motor cavity is located.

<img src="imgs/IMG_6234.JPEG" alt="Thumb body with fishing line routed through" width="400"/>

<img src="imgs/IMG_6236.JPEG" alt="Thumb body — another angle showing fishing line routing" width="400"/>

**3.** Wind the fishing line around the spool (drum) mounted on the motor shaft. The line enables bidirectional rotational motion of the thumb — when the motor turns one way the thumb flexes, and the other way it extends.

<img src="imgs/IMG_6238.JPEG" alt="Motor with fishing line wound around spool — not yet inserted" width="400"/>

<img src="imgs/IMG_6239.JPEG" alt="Motor with fishing line wound around spool — closeup" width="400"/>

**4.** Once the fishing line is properly wound around the spool, insert the motor into the thumb body cavity and secure the motor cap. You can see the glued knot holding the fishing line in place.

<img src="imgs/IMG_6243.JPEG" alt="Motor inserted into thumb body — glued knot visible" width="400"/>

<img src="imgs/IMG_6242.JPEG" alt="Thumb module — another angle showing motor, spool, and wiring" width="400"/>

**5.** Place the thumb body into the bridge (`wrist_yaw_gears_housing(bridge).stl`). The thumb connects at its designated mounting point with a pivot screw.

<img src="imgs/IMG_6244.JPEG" alt="Thumb placed into the bridge body" width="400"/>

<img src="imgs/D65793F4-441E-48D4-A2DA-A69819939A34.jpg" alt="Thumb module attached to bridge — motor and spool visible" width="500"/>

**6.** Route the fishing line through the thumb body and out the other side of the bridge (yaw gears housing). Tie a knot on the other end and apply hot glue to secure it, same as the first knot. Route the thumb motor wires for later connection to the controller.

---

## Step 3: Wrist

The DigiArm has a dual-axis wrist providing ulnar/radial deviation and pronation/supination. The ulnar/radial deviation is actuated by a 12:132 bevel gear pair. Pronation/supination is actuated by a 9:13:36 planetary gear system (9-tooth sun gear, three 13-tooth planet gears, 36-tooth ring gear).

### Parts Needed
- Motors housing (tower), yaw gears housing (bridge), roll gears housing, sleeve, back cover, cable caps, motor lock pin (from `stl_files/wrist/`)
- Yaw motor pinion, roll motor pinion, 3x roll planet gears
- 1x Micro metal gear DC motor (6V, 1:100 gear ratio) — for ulnar/radial deviation
- 1x Micro metal gear DC motor (6V, 1:210 gear ratio) — for pronation/supination
- Hex headless screws, machine screws

---

### a) Wrist Motors Housing (Tower)

**1.** The tower (black printed part) houses both the ulnar/radial deviation and pronation/supination motors. It has slots for the motors and openings for wiring.

<img src="imgs/IMG_6212.JPEG" alt="Wrist motors housing (tower) — front view" width="400"/>  <img src="imgs/IMG_6213.JPEG" alt="Tower — bottom view showing motor slots" width="400"/>

**2.** Insert the rear motor (for pronation/supination, 1:210 gear ratio) into the tower. Attach the roll motor pinion (9-tooth sun gear) to this motor's shaft.

<img src="imgs/IMG_6214.JPEG" alt="Tower bottom — motor shaft visible" width="400"/>

<img src="imgs/IMG_6215.JPEG" alt="Attaching pinion to motor shaft with hex screw" width="400"/>

<img src="imgs/IMG_6216.JPEG" alt="Tower with both motors installed" width="400"/>

---

### b) Pronation/Supination Mechanism

**1.** Place the roll gears housing (white ring gear, 36-tooth) over the tower. The rear motor's 9-tooth sun gear pinion should sit at the center of the ring gear.

<img src="imgs/IMG_6217.JPEG" alt="Roll gears housing placed over tower — sun gear pinion at center" width="400"/>

**2.** Insert the three 13-tooth planetary gears around the sun gear inside the ring gear housing.

<img src="imgs/IMG_6218.JPEG" alt="Three planetary gears placed around sun gear" width="400"/>

**3.** Place the back cover on top and secure with screws.

<img src="imgs/IMG_6219.JPEG" alt="Wrist back cover being screwed on" width="400"/>

<img src="imgs/IMG_6220.JPEG" alt="Pronation/supination mechanism — assembled with back cover" width="400"/>

---

### c) Ulnar/Radial Deviation Mechanism

**1.** Insert the forward motor (for ulnar/radial deviation, 1:100 gear ratio) into the tower. Attach the yaw motor pinion to the motor shaft and secure it with a hex headless screw. This smaller 12-tooth bevel gear will mesh with the 132-tooth gear integrated into the bridge housing.

The forward motor in the tower drives the 12:132 bevel gear pair for ulnar/radial deviation. The larger 132-tooth gear is printed in-place as part of the bridge housing. Mount the bridge onto the tower so that the bevel gears mesh. The gear is positioned on the upper portion of the bridge (when palm faces downward) so gravity assists with gear engagement.

<img src="imgs/IMG_6221.JPEG" alt="Tower with bridge mounted — bevel gears meshing" width="400"/>

**2.** Insert the motor lock pin (`wrist_motor_lock_pin.STL`) into the slot on the side of the tower to secure the ulnar/radial deviation motor in place and prevent it from shifting during operation.

<img src="imgs/IMG_6228.JPEG" alt="Tower with motor lock pin inserted on the side" width="400"/>  <img src="imgs/IMG_6229.JPEG" alt="Tower with motor lock pin — another angle" width="400"/>


---

## Step 4: Bringing It All Together

### a) Sliding Finger Cables through the Bridge

The thumb module should already be placed in the bridge from Step 2. Now we route the finger cables through the bridge before assembling everything.

**1.** Take the four completed finger modules with their wiring harnesses (twisted wire pairs with connectors).

<img src="imgs/IMG_6247.JPEG" alt="Four finger modules with wiring harnesses, thumb module on the side" width="500"/>

**2.** Route each finger's wiring cable through the bridge toward the back (wrist side). Thread all four cables through.

<img src="imgs/IMG_6249.JPEG" alt="Bridge with thumb — wiring cables being routed through" width="400"/>

<img src="imgs/IMG_6250.JPEG" alt="Bridge with wiring routed through — back view" width="400"/>

<img src="imgs/IMG_6251.JPEG" alt="All finger and thumb wiring cables routed through the bridge" width="400"/>

---

### b) Attach the Wrist Sleeve and Route Cables

**1.** Attach the sleeve to the wrist assembly. The sleeve connects the wrist to the hand, allowing pronation/supination rotation (total range: 230°).

**2.** Route all wiring (finger motors, thumb motor, wrist motors) through the cable caps and the wrist sleeve. The cable caps protect the wiring during rotation. Ensure the wires don't interfere with the rotation mechanism.

<img src="imgs/IMG_6253.JPEG" alt="Wires being routed through the wrist" width="400"/>  <img src="imgs/IMG_6254.JPEG" alt="Wrist and hand — showing sleeve connection" width="400"/>

<img src="imgs/IMG_6255.JPEG" alt="Hand and wrist assembled — wires routed through wrist" width="400"/>

<img src="imgs/IMG_6257.JPEG" alt="Wrist — back view showing wire routing" width="400"/>

<img src="imgs/IMG_6256.JPEG" alt="Wrist with sleeve assembled" width="500"/>

---

### c) Splay Mechanism

The splay mechanism enables manual adjustment of finger spacing (adduction/abduction) without requiring a motor. A rack-and-pinion system with a single rack engages with individual pinions attached to each finger base. By sliding the rack linearly within a fixed cover, users can adjust finger spacing across five discrete positions and lock the configuration in place using their contralateral hand.

The spacing ranges from fully closed (all fingers parallel) to fully open (index: -12°, middle: 0°, ring: 10°, little: 19° relative to the central axis).

**1.** Lay out the splay parts: the outer cover (with screw posts) and the inner cover (palm side).

<img src="imgs/IMG_6245.JPEG" alt="Splay outer cover and inner cover — parts laid out" width="500"/>

<img src="imgs/IMG_6269.JPEG" alt="Splay covers with screw posts" width="500"/>

<img src="imgs/IMG_6246.JPEG" alt="Splay inner cover — motor driver board visible through window" width="400"/>

**2.** Place the inner cover (palm side) over the finger motor mounts in the bridge, sandwiching them in place. Install the splay rail — it slides linearly to engage with the finger base pinions and control spacing. Secure with screws, then place the splay screw cap on top to lock the assembly.

**3.** Slide the fingers into the splay and fix them in place.

<img src="imgs/IMG_6270.JPEG" alt="Fingers attached to the splay — palm view" width="600"/>

<img src="imgs/IMG_6271.JPEG" alt="Fingers attached to the splay — top view" width="600"/>

---

### d) Attach the Outer Cover

**1.** Mount the splay outer cover on top with screws. The window in the cover provides access to the motor driver board for the finger and thumb motors.

<img src="imgs/4E541DB1-D495-4BF1-A518-B832C39442F5.jpg" alt="Completed DigiArm — outer cover attached" width="600"/>

---

## Motor Testing

After assembly, test each motor individually using a DC power supply at the motor's rated voltage. A motor testing video is available:

📹 [`motor_check.MP4`](imgs/motor_check.MP4)

Verify that:
- Each finger opens and closes smoothly with no binding
- The bevel gear meshes correctly with the motor pinion in each finger
- The fishing line tension is sufficient — retie if the finger does not fully close
- The thumb drum rotates and actuates the thumb
- The splay mechanism slides smoothly across all five positions
- Both wrist axes (ulnar/radial deviation and pronation/supination) rotate freely

---

## Troubleshooting

- **Finger does not bend fully:** Check the fishing line tension. Retie the knots tighter at the cable tensioner. Ensure the line is routed correctly through both upper and lower tunnel channels.
- **Gears grinding or skipping:** File down any rough spots on the 3D-printed gears. Ensure the bevel gear is seated properly and meshes smoothly with the pinion.
- **Motor does not fit in mount:** File the interior of the motor mount cavity. Some printers produce slightly tighter tolerances.
- **Filament pins are loose:** Melt the ends with a soldering iron to create a mushroom head that prevents the pin from sliding out.
- **Wrist rotation is stiff:** Check that wires are not caught in the planetary gear mechanism. Ensure the planet gears spin freely.

---

*This manual is part of the [DigiArm project](../../). For questions or issues, please open a GitHub issue or contact Dean Zadok at [deanzadok@campus.technion.ac.il](mailto:deanzadok@campus.technion.ac.il).*
