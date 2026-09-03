import processing.serial.*;

Serial port;
int maxDist = 400;
float[] distances = new float[181];

void setup() {
  size(900, 650);
  smooth();
  String[] ports = Serial.list();
  if (ports.length > 0) {
    port = new Serial(this, ports[ports.length - 1], 9600);
    port.bufferUntil('.');
  }
}

void draw() {
  background(8, 12, 25);
  translate(width / 2, height - 80);

  noFill();
  strokeWeight(1);

  for (int i = 1; i <= 4; i++) {
    float r = i * 100;
    stroke(0, 80, 160, 40);
    arc(0, 0, r * 2, r * 2, PI, TWO_PI);
  }

  for (int a = 0; a <= 180; a += 30) {
    float rad = PI + radians(a);
    stroke(0, 60, 130, 40);
    line(0, 0, cos(rad) * 400, sin(rad) * 400);
  }

  for (int i = 0; i <= 180; i++) {
    if (distances[i] > 0 && distances[i] < maxDist) {
      float rad = PI + radians(i);
      float d = map(distances[i], 0, maxDist, 0, 400);

      color c;
      if (distances[i] < 50) {
        c = color(255, 50, 50);
      } else if (distances[i] < 150) {
        c = color(255, 160, 30);
      } else {
        c = color(30, 220, 80);
      }

      stroke(c);
      strokeWeight(2);
      line(0, 0, cos(rad) * d, sin(rad) * d);
    }
  }

  float sweepAngle = (frameCount * 3) % 180;
  float sweepRad = PI + radians(sweepAngle);
  stroke(0, 255, 180, 200);
  strokeWeight(2);
  line(0, 0, cos(sweepRad) * 400, sin(sweepRad) * 400);

  noStroke();
  fill(0, 255, 180);
  ellipse(0, 0, 8, 8);

  fill(0, 180, 255);
  textSize(16);
  textAlign(CENTER);
  text("RADAR", 0, -420);

  pushMatrix();
  translate(-width / 2, height / 2 - 60);

  fill(30, 220, 80);
  noStroke();
  rect(20, 0, 12, 12, 2);
  fill(200);
  textSize(11);
  textAlign(LEFT);
  text("Lejos (>150cm)", 40, 11);

  fill(255, 160, 30);
  noStroke();
  rect(20, 22, 12, 12, 2);
  fill(200);
  text("Medio (50-150cm)", 40, 33);

  fill(255, 50, 50);
  noStroke();
  rect(20, 44, 12, 12, 2);
  fill(200);
  text("Peligro (<50cm)", 40, 55);
  popMatrix();
}

void serialEvent(Serial p) {
  String line = p.readStringUntil('.');
  if (line == null) return;
  line = trim(line);
  String[] parts = split(line, ',');
  if (parts.length >= 2) {
    int angle = int(parts[0]);
    int dist = int(parts[1]);
    if (angle >= 0 && angle <= 180) {
      distances[angle] = dist;
    }
  }
}
