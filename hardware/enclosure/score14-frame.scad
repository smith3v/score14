// Whole-enclosure form study. Millimetres. No mounting or print details.
width = 374;
display_width = 320;
display_height = 160;
display_depth = 14.8;
display_recess = 4;    // Behind bezel face, measured normal to the display
opening_width = 354;
opening_height = 162;
mount_x = 170;
mount_rows = [42, 100, 158];
ledge_inner_x = 163;
ledge_depth = 9;
screw_clearance = 3.4;  // M3 clearance in the removable plate
insert_pocket = 4.2;   // Layout diameter, match the selected insert before printing
bays = 2;
face_length = 200;
tilt = 30;             // Rearward from vertical
deck_depth = 42;       // Horizontal top surface
deck_thickness = 2.5;
bezel_thickness = 2;
rail = 9;
brace_stock = 7;
rib = 7;
end_rib = 10;
centre_rib = 12;
centre_web_setback = 34; // Horizontal offset behind the panel
panel_bottom = (face_length - display_height) / 2;

height = face_length * cos(tilt);
crest = face_length * sin(tilt);
// The single-panel deck is centered between two equal slopes.
base_depth = 2 * crest + deck_depth;
half = width / 2;
front = [0, 0];
toe = [base_depth - rail, 0];
crown = [crest, height - rail];
heel = [crest + deck_depth - rail, height - rail];

// Removable carrier in panel coordinates. Interface positions are for layout.
carrier_width = 352;
carrier_height = 140;
carrier_thickness = 3;
carrier_gap = 4;
carrier_front = -display_recess-display_depth-carrier_gap;
carrier_back = carrier_front-carrier_thickness;

// A rib joins two rectangular pads. Each anchor gives its front/lower corner.
module beam(x1, a, x2, b, w, stock=rail) {
    hull() {
        translate([x1-w/2, a[0], a[1]]) cube([w, stock, stock]);
        translate([x2-w/2, b[0], b[1]]) cube([w, stock, stock]);
    }
}

module frame() {
    // Front bezel follows the panel plane; clip its ends at the base and deck.
    intersection() {
        face_plane() {
            difference() {
                translate([-half,0,-bezel_thickness]) cube([width,face_length,bezel_thickness]);
                translate([-opening_width/2,(face_length-opening_height)/2,-bezel_thickness-1])
                    cube([opening_width,opening_height,bezel_thickness+2]);
            }
            side_ribs();
        }
        translate([-half,-rail,0]) cube([width,base_depth+rail,height]);
    }
    for (a = [front, toe, crown, heel])
        beam(-half+rib/2, a, half-rib/2, a, rib);
    // Fill each upper corner between the front side wall, deck and rear rib.
    for (side = [-1,1])
        scale([side,1,1]) hull() {
            face_plane() translate([half-end_rib,face_length-22,carrier_back])
                cube([end_rib,10,rail]);
            translate([half-end_rib,crest,height-rail])
                cube([end_rib,deck_depth,rail]);
            // Follow the rear rib down one pad height to close the corner.
            translate([half-end_rib,heel[0]+rail*tan(tilt),heel[1]-rail])
                cube([end_rib,rail,rail]);
        }
    translate([-half, crest, height-deck_thickness]) cube([width, deck_depth, deck_thickness]);
    // Transverse webs outline the side profile and carry the button deck.
    for (k = [0:bays]) {
        w = (k == 0 || k == bays) ? end_rib : centre_rib;
        x = -half + end_rib/2 + k*(width-end_rib)/bays;
        stock = (k == 0 || k == bays) ? rail : brace_stock;
        setback = (k == 0 || k == bays) ? 0 : centre_web_setback;
        beam(x, front + [setback,0], x, [crest+setback,height-stock], w, stock);
        beam(x, toe, x, heel, w, stock);
        beam(x, front, x, toe, w, stock);
    }
    // Alternate diagonals in the rear and base planes. Bays stay open.
    brace_heel = heel + [0, rail-brace_stock];
    for (k = [0:bays-1]) {
        x1 = -half + end_rib/2 + k*(width-end_rib)/bays;
        x2 = x1 + (width-end_rib)/bays;
        beam(x1, k%2==0 ? toe : brace_heel, x2, k%2==0 ? brace_heel : toe, rib, brace_stock);
        beam(x1, k%2==0 ? front : toe, x2, k%2==0 ? toe : front, rib, brace_stock);
    }
}

module mount_holes(diameter, bottom, depth) {
    for (side = [-1,1], y = mount_rows)
        translate([side*mount_x,y,bottom]) cylinder(d=diameter,h=depth,$fn=32);
}

module side_ribs() {
    ledge_back = carrier_back-ledge_depth;
    difference() {
        for (side = [-1,1])
            scale([side,1,1]) {
                // Continuous side wall connects the bezel to the recessed ledge.
                translate([opening_width/2,0,ledge_back])
                    cube([half-opening_width/2,face_length,-ledge_back-1]);
                translate([ledge_inner_x,0,ledge_back])
                    cube([half-ledge_inner_x,face_length,ledge_depth]);
            }
        mount_holes(insert_pocket, carrier_back-6, 7);
    }
}

// Display and score are visual references. Panel body follows the supplier outline.
module face_plane() { rotate([90-tilt,0,0]) children(); }
module panel() {
    face_plane() translate([-display_width/2,panel_bottom,-display_recess-display_depth])
        cube([display_width,display_height,display_depth]);
}
// [x centre, height along the face, opening width, opening height]
hub75_opening = [-105, 100, 34, 16];
power_opening = [105, 100, 22, 16];

module carrier() {
    face_plane() difference() {
        translate([-carrier_width/2,(face_length-carrier_height)/2,carrier_back])
            cube([carrier_width,carrier_height,carrier_thickness]);
        mount_holes(screw_clearance, carrier_back-1, carrier_thickness+2);
        for (opening = [hub75_opening, power_opening])
            translate([opening[0]-opening[2]/2,opening[1]-opening[3]/2,carrier_back-1])
                cube([opening[2],opening[3],carrier_thickness+2]);
    }
}

// Separate keepout envelopes for carrier-side connectors and boards.
module rear_envelope(x, y, w, h, depth, gap) {
    face_plane() translate([x-w/2,y-h/2,carrier_back-gap-depth])
        cube([w,h,depth]);
}

module connector_envelopes() {
    for (opening = [hub75_opening, power_opening])
        rear_envelope(opening[0],opening[1],opening[2]-2,opening[3]-2,10,0);
}

module board_envelopes() {
    rear_envelope(-62,105,50.01,42,15.7,5); // ESP32-S3 driver
    rear_envelope(58,110,38,23,10,5);      // MCP23017 expander
    rear_envelope(60,64,76,25,14,5);       // Reserved Mini PCB area
}

module glyph(segments) {
    // Seven segments, ordered clockwise from the top, then the middle.
    bars = [[0,42,38,7],[16,21,7,37],[16,-21,7,37],
            [0,-42,38,7],[-16,-21,7,37],[-16,21,7,37],[0,0,38,7]];
    for (i=segments) {
        b=bars[i];
        translate([b[0]-b[2]/2,b[1]-b[3]/2,0]) cube([b[2],b[3],0.5]);
    }
}
module score() {
    face_plane() translate([0,face_length/2,-display_recess]) {
        translate([-104,0,0]) glyph([1,2]);
        translate([-54,0,0]) glyph([0,1,6,4,3]);
        for (y=[-14,14]) translate([-4,y,0]) cube([8,8,0.5]);
        translate([54,0,0]) glyph([0,1,2,3,4,5]);
        translate([104,0,0]) glyph([0,1,2,3,4,5,6]);
    }
}
module caps(positions) {
    for (x=positions)
        translate([x,crest+deck_depth/2,height])
            cylinder(h=3,d=10,$fn=32);
}

button_positions = [-96,-64,48,80];
reset_position = 135;

color("SlateGray") frame();
color("#16222b") panel();
color("LightSlateGray") carrier();
color("Gainsboro") connector_envelopes();
color("SeaGreen") board_envelopes();
color("Orange") score();
color("DimGray") caps(button_positions);
color("FireBrick") caps([reset_position]);
