#include "formulas.h"
#include <list>
using namespace std;


map<string, list<string>> formulas = {
    {"d = vt", {"distance", "speed", "velocity", "time"}},
    {"s = vt", {"displacement", "velocity", "speed", "time"}},
    {"a = (v - u) / t", {"acceleration", "initial speed", "final speed", "time"}},
    {"F = ma", {"force", "mass", "acceleration"}},
    {"W = mg", {"weight", "mass", "gravity", "gravitational field strength"}},
    {"E[w] = Fd", {"work done", "force", "distance"}},
    {"E[p] = mgh", {"gravitational potential energy", "mass", "gravity", "gravitaional field strength", "height"}},
    {"E[k] = 1/2 mv²", {"kinetic energy", "mass", "velocity", "speed"}},
    {"Q = It", {"charge", "current", "time"}},
    {"V = IR", {"voltage", "potential difference", "current", "resistance"}},
    {"V[2] = (R[2] / (R[1] + R[2])) V[s]", {"voltage", "potential difference", "resistance"}},
    {"V[1] / V[2] = R[1] / R[2]", {"voltage", "potential difference", "resistance"}},
    {"R[T] = R[1] + R[2] + ...", {"resistance", "resistance"}},
    {"1 / R[T] = 1 / R[1] + 1 / R[2] + ...", {"resistance", "resistance"}},
    {"P = E / t", {"power", "energy", "energy transferred", "time"}},
    {"P = IV", {"power", "current", "voltage", "potential difference"}},
    {"P = I²R", {"power", "current", "resistance"}},
    {"P = V² / R", {"power", "voltage", "potential difference", "resistance"}},
    {"E[h] = cm[delta]T", {"heat energy", "heat capacity", "mass", "change in temperature", "initial temperature", "final temperature"}},
    {"E[h] = ml", {"heat energy", "mass", "specific latent heat"}},
    {"p = F / A", {"pressure", "force", "area"}},
    {"p[1]V[1] = p[2]V[2]", {"pressure", "gas volume", "volume"}},
    {"p[1] / T[1] = p[2] / T[2]", {"pressure", "change in temperature", "initial temperature", "final temperature"}},
    {"V[1] / T[1] = V[2] / T[2]", {"volume", "gas volume", "change in temperature", "initial temperature", "final temperature"}},
    {"pV / T = constant", {"pressure", "volume", "absolute temperature"}},
    {"f = N / t", {"frequency", "number of waves", "time"}},
    {"v = fλ", {"wavespeed", "frequency", "wavelength"}},
    {"T = 1 / f", {"period", "frequency"}},
    {"A = N / t", {"radioactivity", "number of decays", "time"}},
    {"D = E / m", {"absorbed dose", "energy absorbed", "mass"}},
    {"H = Dw[r]", {"equivalent dose", "absorbed dose", "radiation weighting factor"}},
    {"H(.) = H / t", {"equivalent dose rate", "equivalent dose", "time"}}
};