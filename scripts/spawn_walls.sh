#!/usr/bin/env bash
# =============================================================================
# scripts/spawn_walls.sh
# Spawns paint walls using gz service with properly escaped inline SDF.
# =============================================================================

WORLD="default"
if ! gz topic -l 2>/dev/null | grep -q "/world/${WORLD}/"; then
    DETECTED=$(gz topic -l 2>/dev/null | grep "^/world/" \
               | sed 's|/world/||;s|/.*||' | grep -v "^$" | head -1)
    [ -n "$DETECTED" ] && WORLD="$DETECTED"
fi

echo "[INFO] Spawning walls into world: $WORLD"
SERVICE="/world/${WORLD}/create"

spawn_wall() {
    local name="$1" x="$2" y="$3" z="$4"
    local ro="$5" pi="$6" ya="$7"
    local sx="$8" sy="$9" sz="${10}"
    local r="${11}" g="${12}" b="${13}"

    # Build the --req string using a Python heredoc to avoid shell quoting
    # Python handles all the escaping and calls gz service directly
    python3 - "$name" "$x" "$y" "$z" "$ro" "$pi" "$ya" \
                      "$sx" "$sy" "$sz" "$r" "$g" "$b" \
                      "$SERVICE" << 'PYEOF'
import subprocess, sys

name,x,y,z,ro,pi,ya,sx,sy,sz,r,g,b,service = sys.argv[1:]

# Build SDF as a Python string — no shell quoting involved
sdf = (
    '<?xml version="1.0"?>'
    '<sdf version="1.10">'
    f'<model name="{name}">'
    '<static>true</static>'
    f'<pose>{x} {y} {z} {ro} {pi} {ya}</pose>'
    '<link name="link">'
    '<collision name="col">'
    f'<geometry><box><size>{sx} {sy} {sz}</size></box></geometry>'
    '</collision>'
    '<visual name="vis">'
    f'<geometry><box><size>{sx} {sy} {sz}</size></box></geometry>'
    '<material>'
    f'<ambient>{r} {g} {b} 1</ambient>'
    f'<diffuse>{r} {g} {b} 1</diffuse>'
    '</material>'
    '</visual>'
    '</link>'
    '</model>'
    '</sdf>'
)

# Use --req with escaped quotes so protobuf gets a valid string field
req = 'sdf: "' + sdf.replace('\\', '\\\\').replace('"', '\\"') + '"'

result = subprocess.run(
    ["gz", "service",
     "-s", service,
     "--reqtype", "gz.msgs.EntityFactory",
     "--reptype", "gz.msgs.Boolean",
     "--timeout", "5000",
     "--req", req],
    capture_output=True, text=True
)
combined = result.stdout + result.stderr
ok = "data: true" in combined
print(f"  {'[OK] ' if ok else '[FAIL]'} {name}")
if not ok:
    print(f"         {combined.strip()[:150]}")
PYEOF
}

#           name         x    y     z    ro  pi  ya       sx    sy    sz    r     g     b
spawn_wall "wall_north"  0    10    2.0   0   0   0       12.0  0.25  4.0   0.95  0.95  0.95
spawn_wall "wall_south"  0   -10    2.0   0   0   0       12.0  0.25  4.0   0.65  0.65  0.65
spawn_wall "wall_east"   6    0     2.0   0   0   1.5708  20.5  0.25  4.0   0.65  0.65  0.65
spawn_wall "wall_west"  -6    0     2.0   0   0   1.5708  20.5  0.25  4.0   0.65  0.65  0.65
spawn_wall "gsu_body"   -3   -3     0.45  0   0   0        0.6   0.4   0.9   0.10  0.10  0.10

echo ""
echo "[INFO] Done."