use <servo_calibration_base.scad>
use <servo_calibration_scale.scad>
use <servo_holder.scad>
use <servo_calibration_pointer.scad>


base_thickness = 3;
platform_height = 34.5;

// Bottom plate
color("LightGray")
    calibration_base();

// Measurement ring, flipped into operating position
color("Orange", 0.6)
    translate([0, 0, base_thickness + platform_height])
        rotate([180, 0, 0])
            calibration_platform();
            
color("White")
    translate([-5.2, 0, base_thickness])
        servo_holder();
        
color("Red")
    translate([0, 0, base_thickness + 36.5])
        calibration_pointer();
        
module servo_model() {

    // Servo housing
    color("RoyalBlue")
        translate([-22.8/2, -12.2/2, 0])
            cube([22.8, 12.2, 22.3]);

    // Mounting tabs
    color("RoyalBlue")
        translate([-32.2/2, -12.2/2, 16])
            cube([32.2, 12.2, 2.5]);

    // Simplified shaft housing
    color("RoyalBlue")
        translate([5.2, 0, 22.3])
            cylinder(h=9.7, d=10, $fn=60);

    // Horn
    color("White")
        translate([5.2, -2.5, 31.6])
            cube([15.8, 5, 1.4]);
}

// Position servo inside holder
translate([-5.2, 0, base_thickness + 3.5])
    servo_model();