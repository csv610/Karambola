import karambola as kb

def analyze_box():
    # Create a simple unit cube triangulation manually
    surf = kb.Triangulation()
    
    # Vertices of a unit cube
    v = [
        surf.append_vertex(0,0,0, 0), surf.append_vertex(1,0,0, 1),
        surf.append_vertex(1,1,0, 2), surf.append_vertex(0,1,0, 3),
        surf.append_vertex(0,0,1, 4), surf.append_vertex(1,0,1, 5),
        surf.append_vertex(1,1,1, 6), surf.append_vertex(0,1,1, 7)
    ]
    
    # 12 triangles (2 per face)
    surf.append_triangle(v[0], v[1], v[2], -300)
    surf.append_triangle(v[0], v[2], v[3], -300)
    # ... (other faces omitted for brevity in example)
    
    surf.create_vertex_polygon_lookup_table()
    
    w000 = kb.calculate_w000(surf)
    print(f"Volume (w000): {w000[-300].value}")

if __name__ == "__main__":
    try:
        analyze_box()
    except ImportError:
        print("Run 'cmake -DBUILD_PYTHON=ON ..' and install the module first.")
