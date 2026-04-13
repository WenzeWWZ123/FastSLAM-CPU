def generate_report():
    with open('slam_output_log.txt', 'r') as f:
        lines = f.readlines()

    total_frames = 0
    total_time = 0.0
    avg_fps = 0.0

    for line in lines:
        if "Total frames:" in line:
            total_frames = int(line.split(":")[1].strip())
        if "Total time:" in line:
            total_time = float(line.split(":")[1].strip()[:-1])
        if "Average FPS:" in line:
            avg_fps = float(line.split(":")[1].strip())

    with open('report.md', 'w') as f:
        f.write(f"# SLAM Evaluation Report\n\n")
        f.write(f"## Summary\n")
        f.write(f"- Total Frames Processed: {total_frames}\n")
        f.write(f"- Total Time: {total_time:.2f} seconds\n")
        f.write(f"- Average FPS: {avg_fps:.2f}\n\n")
        f.write(f"## Trajectory Visualization\n")
        f.write(f"![Trajectory](trajectory.png)\n")

generate_report()
