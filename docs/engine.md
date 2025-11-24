# Game engine

### Architechture
```mermaid
---
config:
  theme: redux
---
flowchart TB
    A["Game engine"]
    B["Registry"]

    subgraph Network
        N1["Components"]
        N2["Systems"]
    end

    subgraph Graphical
        G1["Components"]
        G2["Systems"]
    end

    subgraph Physical
        P1["Components"]
        P2["Systems"]
    end

    subgraph Control
        C1["Components"]
        C2["Systems"]
    end

    subgraph Games
        A1["Client"]
        A2["Server"]
    end

    A-->B
    A-->Network
    A-->Graphical
    A-->Physical
    A-->Control
    A1<-->A
    A2<-->A

    A@{shape: diam}
    B@{shape: docs}

    style A stroke:#000000,fill:#FFCDD2,stroke-width:2px,stroke-dasharray: 0
    style A1 stroke:#000000,fill:#b7dfe4,stroke-width:2px,stroke-dasharray: 0
    style A2 stroke:#000000,fill:#b7dfe4,stroke-width:2px,stroke-dasharray: 0
    style Games stroke:#000000,fill:#87d2dd,stroke-width:1px,stroke-dasharray: 0

```
