# Fanuc RS232 protocol

- In pictures
  - Cable connections
    - REQ: brown
    - ACK: grey
    - RS232: black
  - Scope:
    - REQ: yellow (C1)
    - ACK: green (C2)
    - RS232: orange (C3)
- Note:
  - The **rising edge** of ACK signifies the successful reception of data by the HS2.
  - Conversely, it's important to note that the **falling edge** of ACK doesn't necessarily denote transmission activity.
  - For example, ACK is low after startup, so the first falling edge can only occur after the first successful transmission.
