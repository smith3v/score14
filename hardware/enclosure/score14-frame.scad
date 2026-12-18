// Whole-enclosure form study. Millimetres. No mounting or print details.
width = 330;
display_width = 320;
display_height = 160;
display_depth = 14.8;
panel_gap = 0.5;       // Proposed clearance at each edge
bays = 2;
face_length = 200;
tilt = 30;             // Rearward from vertical
deck_depth = 42;       // Horizontal top surface
deck_thickness = 2.5;
bezel_thickness = 2;
rail = 7;
rib = 5;
end_rib = 4;
centre_web_setback = 27; // Horizontal offset behind the panel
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

// A rib joins two rectangular pads. Each anchor gives its front/lower corner.
module beam(x1, a, x2, b, w) {
    hull() {
        translate([x1-w/2, a[0], a[1]]) cube([w, rail, rail]);
        translate([x2-w/2, b[0], b[1]]) cube([w, rail, rail]);
    }
}

module frame() {
    // Front bezel follows the panel plane; clip its ends at the base and deck.
    intersection() {
        face_plane() difference() {
            translate([-half,0,-bezel_thickness]) cube([width,face_length,bezel_thickness]);
            translate([-display_width/2-panel_gap, panel_bottom-panel_gap, -bezel_thickness-1])
                cube([display_width+2*panel_gap, display_height+2*panel_gap, bezel_thickness+2]);
        }
        translate([-half,-rail,0]) cube([width,base_depth+rail,height]);
    }
    for (a = [front, toe])
        beam(-half+rib/2, a, half-rib/2, a, rib);
    translate([-half, crest, height-deck_thickness]) cube([width, deck_depth, deck_thickness]);
    // Transverse webs outline the side profile and carry the button deck.
    for (k = [0:bays]) {
        w = (k == 0 || k == bays) ? end_rib : rib;
        x = -half + end_rib/2 + k*(width-end_rib)/bays;
        setback = (k == 0 || k == bays) ? 0 : centre_web_setback;
        beam(x, front + [setback,0], x, crown + [setback,0], w);
        beam(x, toe, x, heel, w);
        beam(x, front, x, toe, w);
    }
    // Alternate diagonals in the rear and base planes. Bays stay open.
    for (k = [0:bays-1]) {
        x1 = -half + end_rib/2 + k*(width-end_rib)/bays;
        x2 = x1 + (width-end_rib)/bays;
        beam(x1, k%2==0 ? toe : heel, x2, k%2==0 ? heel : toe, rib);
        beam(x1, k%2==0 ? front : toe, x2, k%2==0 ? toe : front, rib);
    }
}

// Display and score are visual references. Panel body follows the supplier outline.
module face_plane() { rotate([90-tilt,0,0]) children(); }
module panel() {
    face_plane() translate([-display_width/2,panel_bottom,-display_depth])
        cube([display_width,display_height,display_depth]);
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
    face_plane() translate([0,face_length/2,0]) {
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
color("Orange") score();
color("DimGray") caps(button_positions);
color("FireBrick") caps([reset_position]);
