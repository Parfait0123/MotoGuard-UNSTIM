// MotoGuard UNSTIM - enclosures for the on-board module and the fingerprint reader
// Units are millimetres.
//
// Select the part to render with the `part` variable. Examples:
//   openscad -D 'part="main_base"' -o main_base.stl motoguard_enclosure.scad
//   openscad -D 'part="exploded"'  -o exploded.png  motoguard_enclosure.scad
//
// Parts: assembly, exploded, main_open, print_plate, main_base, main_lid,
//        reader_base, reader_lid, clamp_upper, clamp_lower
//
// The component sizes below are reference values. Check them against the real
// parts before printing, and edit the numbers if a part is different.

part = "assembly";

$fn = 48;

// ------------------------------------------------------------ general settings
wall      = 2.4;   // wall thickness
floor_t   = 2.4;   // floor thickness of the boxes
lid_t     = 3.0;   // lid thickness
tol       = 0.3;   // fit tolerance
corner_r  = 4;     // rounded corner radius
ear_d     = 10;    // diameter of the screw ears
ear_off   = 4;     // how far the ear centre sits outside the box corner
ear_h     = 9;     // height of the base ears
screw_tap = 2.6;   // hole for an M3 self-tapping screw
screw_clr = 3.4;   // clearance hole for an M3 screw
lug_len   = 16;    // mounting lug length
lug_hole  = 5.2;   // mounting lug hole

// ------------------------------------------------------------ main box
// Inner cavity of the main box [x, y, z]
inner = [124, 100, 28];

// Reference sizes of the components [x, y, z]
esp32  = [55, 28, 13];   // ESP32 development board with headers
gsm    = [50, 35, 10];   // 4G and GNSS breakout board
relay  = [30, 22, 22];   // latching automotive relay, 12 V
buck   = [45, 22, 14];   // 12 V to 5 V converter board
batt   = [78, 22, 20];   // single 18650 cell holder
accel  = [21, 16, 4];    // motion sensor board
buzzer = [12, 12, 8];    // buzzer

// Positions of the components in the cavity (inner front-left corner is the origin)
pos_batt   = [4, 4];
pos_relay  = [88, 4];
pos_buck   = [4, 32];
pos_accel  = [56, 32];
pos_buzzer = [90, 36];
pos_esp32  = [4, 66];
pos_gsm    = [66, 62];

gland_d = 12.2;          // cable gland hole (M12)
cord_d  = 2.0;           // sealing cord

ext_x  = inner[0] + 2 * wall;
ext_y  = inner[1] + 2 * wall;
base_h = floor_t + inner[2];

// ------------------------------------------------------------ fingerprint reader
rd_inner = [38, 30, 20];
rd_ext_x = rd_inner[0] + 2 * wall;
rd_ext_y = rd_inner[1] + 2 * wall;
rd_h     = floor_t + rd_inner[2];
sensor_d = 24.4;         // R503 panel mount hole
sensor_h = 15.5;         // sensor body depth, used for the placeholder
cable_d  = 7;
rd_lug_dx = rd_ext_x / 2 + 8;

// ------------------------------------------------------------ handlebar clamp
bar_d        = 22.4;     // 22 mm handlebar plus tolerance
clamp_len    = 2 * rd_lug_dx + 14;
clamp_w      = 36;
clamp_up_h   = 15;
clamp_low_h  = 14;
clamp_scr_dx = 17.5;     // M4 clamp screws

// ------------------------------------------------------------ helpers
module rbox(size, r) {
    hull()
        for (x = [r, size[0] - r], y = [r, size[1] - r])
            translate([x, y, 0]) cylinder(r = r, h = size[2]);
}

module rrect2d(w, h, r) {
    hull()
        for (x = [r, w - r], y = [r, h - r])
            translate([x, y]) circle(r = r);
}

// Screw ears at the four corners of a box. z0 is the bottom of the ear.
module ears(ex, ey, h, hole_d, hole_h, z0) {
    for (ix = [0, 1], iy = [0, 1]) {
        ax = ix == 0 ? corner_r : ex - corner_r;
        ay = iy == 0 ? corner_r : ey - corner_r;
        cx = ix == 0 ? -ear_off : ex + ear_off;
        cy = iy == 0 ? -ear_off : ey + ear_off;
        difference() {
            hull() {
                translate([ax, ay, z0]) cylinder(r = corner_r, h = h);
                translate([cx, cy, z0]) cylinder(d = ear_d, h = h);
            }
            translate([cx, cy, z0 + h - hole_h]) cylinder(d = hole_d, h = hole_h + 0.1);
        }
    }
}

// Flat mounting lugs on the left and right sides, at the middle of the box
module lugs(ex, ey) {
    for (side = [0, 1]) {
        x0 = side == 0 ? -lug_len + 4 : ex - 4;
        difference() {
            translate([x0, ey / 2 - 7, 0]) cube([lug_len, 14, 3]);
            translate([side == 0 ? -lug_len / 2 + 2 : ex + lug_len / 2 - 2, ey / 2, -1])
                cylinder(d = lug_hole, h = 5);
        }
    }
}

// Four corner clips that hold a component in place
module clips(pos, size, h = 6) {
    h2 = h + 0.05;
    t = 1.2;
    l = 8;
    sx = size[0] + 2 * tol;
    sy = size[1] + 2 * tol;
    translate([pos[0] - tol, pos[1] - tol, 0])
        for (ix = [0, 1], iy = [0, 1])
            translate([ix == 0 ? 0 : sx, iy == 0 ? 0 : sy, 0])
                mirror([ix, 0, 0]) mirror([0, iy, 0]) {
                    translate([-t, -t, 0]) cube([l + t, t, h2]);
                    translate([-t, -t, 0]) cube([t, l + t, h2]);
                }
}

// Ring groove on the underside of a lid, for a rubber sealing cord
module cord_groove(ex, ey) {
    a = wall / 2 - 1.1;
    b = wall / 2 + 1.1;
    translate([0, 0, -0.01])
        linear_extrude(1.2)
            difference() {
                translate([a, a]) rrect2d(ex - 2 * a, ey - 2 * a, corner_r - a);
                translate([b, b]) rrect2d(ex - 2 * b, ey - 2 * b, corner_r - b);
            }
}

// ------------------------------------------------------------ main box parts
module main_base() {
    difference() {
        union() {
            rbox([ext_x, ext_y, base_h], corner_r);
            ears(ext_x, ext_y, ear_h, screw_tap, 8, base_h - ear_h);
            lugs(ext_x, ext_y);
        }
        // cavity
        translate([wall, wall, floor_t])
            rbox([inner[0], inner[1], inner[2] + 1], corner_r - wall);
        // three cable glands on the left wall
        for (k = [1, 2, 3])
            translate([-1, ext_y * k / 4, floor_t + 13])
                rotate([0, 90, 0]) cylinder(d = gland_d, h = wall + 2);
    }
    // retaining clips for each component
    translate([wall, wall, floor_t - 0.05]) {
        clips(pos_batt, batt);
        clips(pos_relay, relay);
        clips(pos_buck, buck);
        clips(pos_accel, accel, 4);
        clips(pos_buzzer, buzzer, 5);
        clips(pos_esp32, esp32);
        clips(pos_gsm, gsm);
    }
}

module main_lid() {
    difference() {
        union() {
            rbox([ext_x, ext_y, lid_t], corner_r);
            ears(ext_x, ext_y, lid_t, screw_clr, lid_t + 0.2, 0);
        }
        cord_groove(ext_x, ext_y);
        // engraved name on the top face
        translate([ext_x / 2, ext_y / 2, lid_t - 0.6])
            linear_extrude(0.7)
                text("MotoGuard UNSTIM", size = 9, halign = "center", valign = "center");
    }
}

// ------------------------------------------------------------ reader parts
module reader_base() {
    difference() {
        union() {
            rbox([rd_ext_x, rd_ext_y, rd_h], corner_r);
            ears(rd_ext_x, rd_ext_y, ear_h, screw_tap, 8, rd_h - ear_h);
            lugs(rd_ext_x, rd_ext_y);
        }
        translate([wall, wall, floor_t])
            rbox([rd_inner[0], rd_inner[1], rd_inner[2] + 1], corner_r - wall);
        // cable exit on the front wall
        translate([rd_ext_x / 2, -1, floor_t + 9])
            rotate([-90, 0, 0]) cylinder(d = cable_d, h = wall + 2);
    }
}

module reader_lid() {
    difference() {
        union() {
            rbox([rd_ext_x, rd_ext_y, lid_t], corner_r);
            ears(rd_ext_x, rd_ext_y, lid_t, screw_clr, lid_t + 0.2, 0);
        }
        cord_groove(rd_ext_x, rd_ext_y);
        // sensor hole
        translate([rd_ext_x / 2, rd_ext_y / 2, -1]) cylinder(d = sensor_d, h = lid_t + 2);
    }
}

// ------------------------------------------------------------ handlebar clamp
// The handlebar runs along the y axis, below the upper half and above the lower half.
module clamp_upper() {
    difference() {
        translate([-clamp_len / 2, -clamp_w / 2, 0]) cube([clamp_len, clamp_w, clamp_up_h]);
        translate([0, clamp_w / 2 + 1, 0]) rotate([90, 0, 0]) cylinder(d = bar_d, h = clamp_w + 2);
        for (s = [-1, 1]) {
            translate([s * clamp_scr_dx, 0, -1]) cylinder(d = 4.4, h = clamp_up_h + 2);
            translate([s * rd_lug_dx, 0, clamp_up_h - 8]) cylinder(d = screw_tap, h = 8.1);
        }
    }
}

module clamp_lower() {
    lw = 2 * clamp_scr_dx + 14;
    difference() {
        translate([-lw / 2, -clamp_w / 2, 0]) cube([lw, clamp_w, clamp_low_h]);
        translate([0, clamp_w / 2 + 1, clamp_low_h]) rotate([90, 0, 0]) cylinder(d = bar_d, h = clamp_w + 2);
        for (s = [-1, 1]) {
            translate([s * clamp_scr_dx, 0, -1]) cylinder(d = 4.4, h = clamp_low_h + 2);
            // hexagonal pocket for an M4 nut
            translate([s * clamp_scr_dx, 0, -1]) cylinder(d = 8.2, h = 4.5, $fn = 6);
        }
    }
}

// ------------------------------------------------------------ placeholders for the assembly views
module component(pos, size, col) {
    color(col) translate([pos[0] + wall, pos[1] + wall, floor_t]) cube(size);
}

module main_components() {
    component(pos_batt, batt, "SkyBlue");
    component(pos_relay, relay, "Tomato");
    component(pos_buck, buck, "MediumPurple");
    component(pos_accel, accel, "Orange");
    component(pos_buzzer, buzzer, "DimGray");
    component(pos_esp32, esp32, "MediumSeaGreen");
    component(pos_gsm, gsm, "Goldenrod");
}

module bar_placeholder() {
    color("Silver") translate([0, clamp_w / 2 + 6, 0]) rotate([90, 0, 0]) cylinder(d = 22, h = clamp_w + 12);
}

module sensor_placeholder() {
    color("DarkSlateGray") translate([rd_ext_x / 2, rd_ext_y / 2, -sensor_h + 4])
        cylinder(d = 23, h = sensor_h);
}

// gap = 0 for the assembled view, larger for the exploded view
module main_group(gap) {
    color("SteelBlue") main_base();
    main_components();
    color("LightSteelBlue") translate([0, 0, base_h + gap]) main_lid();
}

module reader_group(gap) {
    c = [-rd_ext_x / 2, -rd_ext_y / 2];
    color("DimGray") translate([0, 0, -clamp_low_h - gap]) clamp_lower();
    bar_placeholder();
    color("SteelBlue") clamp_upper();
    translate([c[0], c[1], clamp_up_h + gap]) {
        color("SteelBlue") reader_base();
        translate([0, 0, rd_h + gap]) {
            color("LightSteelBlue") reader_lid();
            translate([0, 0, gap > 0 ? gap : 0]) sensor_placeholder();
        }
    }
}

// all printable parts laid out flat, in print orientation
module print_plate() {
    color("SteelBlue") main_base();
    color("LightSteelBlue") translate([0, ext_y + 24, 0]) main_lid();
    gx = ext_x + 40;
    color("SteelBlue") translate([gx, 0, 0]) reader_base();
    color("LightSteelBlue") translate([gx, rd_ext_y + 24, 0]) reader_lid();
    color("DimGray") translate([gx + 20, 2 * rd_ext_y + 70, 0]) clamp_lower();
    color("DimGray") translate([gx + 20, 2 * rd_ext_y + 70 + clamp_w + 14, clamp_up_h]) rotate([180, 0, 0]) clamp_upper();
}

// ------------------------------------------------------------ part selector
if (part == "main_base") main_base();
else if (part == "main_lid") main_lid();
else if (part == "reader_base") reader_base();
else if (part == "reader_lid") reader_lid();
else if (part == "clamp_upper") clamp_upper();
else if (part == "clamp_lower") clamp_lower();
else if (part == "main_exploded") main_group(30);
else if (part == "reader_exploded") reader_group(14);
else if (part == "main_assembled") main_group(0);
else if (part == "main_open") { color("SteelBlue") main_base(); main_components(); }
else if (part == "print_plate") print_plate();
else if (part == "reader_assembled") reader_group(0);
else if (part == "exploded") {
    main_group(30);
    translate([ext_x + 110, ext_y / 2, 0]) reader_group(14);
} else {
    main_group(0);
    translate([ext_x + 110, ext_y / 2, 0]) reader_group(0);
}
