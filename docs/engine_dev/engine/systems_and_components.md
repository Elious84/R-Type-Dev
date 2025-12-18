### Position / collisions pipeline
```mermaid
---
config:
  theme: base
  themeVariables:
    primaryColor: '#BBDEFB'
---
flowchart TB
    S1["movement"]
    S2["collisions"]
    S3["position"]

    C1["position"]
    C2["proposed_position"]
    C3["collision"]
    C4["velocity"]
    C5["position"]
    C6["rectangular_hitbox"]
    C7["layer"]
    C8["mask"]

    S1--> C2
    C4-->S1
    C1-->S1

    C2-->S2
    S2-->C3
    C6-->S2
    C7-->S2
    C8-->S2
    C1-->S2

    S3<-->C5
    C2-->S3
    C3-->S3

    S1@{shape: diam}
    S2@{shape: diam}
    S3@{shape: diam}

    style C2 stroke:#000000, fill:#C8E6C9
    style C3 stroke:#000000, fill:#C8E6C9
    style C5 stroke:#000000, fill:#C8E6C9

    style S1 stroke:#000000,fill:#FFCDD2,stroke-width:2px,stroke-dasharray: 0
    style S2 stroke:#000000,fill:#FFCDD2,stroke-width:2px,stroke-dasharray: 0
    style S3 stroke:#000000,fill:#FFCDD2,stroke-width:2px,stroke-dasharray: 0
```