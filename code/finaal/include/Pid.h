#pragma once

// PID-regelaar met begrensde uitgang. De integraal groeit niet verder als de uitgang begrensd is.
class Pid {
 public:
  void reset() {
    integraal = 0;
    eerste = true;
  }

  float bereken(float fout, float dt, float kp, float ki, float kd, float maximum) {
    float afgeleide = eerste ? 0 : (fout - vorige) / dt;
    vorige = fout;
    eerste = false;

    float nieuw = integraal + fout * dt;
    float uitgang = kp * fout + ki * nieuw + kd * afgeleide;
    if (uitgang > maximum) return maximum;
    if (uitgang < -maximum) return -maximum;
    integraal = nieuw;
    return uitgang;
  }

 private:
  float integraal = 0, vorige = 0;
  bool eerste = true;
};
