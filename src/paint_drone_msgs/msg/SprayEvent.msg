# paint_drone_msgs/msg/SprayEvent.msg
# Published each time the drone completes a spray action.

std_msgs/Header header   # timestamp + frame_id

string wall_id           # identifier for the wall that was sprayed
float32 pos_x            # drone X position at spray time (meters, NED local)
float32 pos_y            # drone Y position at spray time
float32 pos_z            # drone Z position at spray time
float32 duration_sec     # how long the spray was active
bool success             # true if spray completed without abort
string notes             # optional free-text (color, pattern, etc.)
