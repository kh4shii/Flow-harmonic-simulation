# Flow harmonics v2 and v3

A short ROOT macro that generates 100,000 particle angles with known elliptic and triangular flow and then measures both back.

The angles follow 1 + 2 v2 cos(2φ) + 2 v3 cos(3φ) and are drawn by accept-reject sampling. v_n is then the mean of cos(nφ).

| | input | measured |
|---|---|---|
| v2 | 0.070 | 0.068 ± 0.002 |
| v3 | 0.040 | 0.037 ± 0.002 |

![Azimuthal distribution](flow_phi.png)

This is easier than a real measurement because the event plane is fixed at zero. In data it has to be estimated from the particles, which needs a resolution correction or cumulants. Non-flow correlations are not included either.

```
root -l -b -q flow_harmonics_vn.c
```
