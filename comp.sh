#!/bin/bash

echo -e "============== Generation & Path-Finding Complexity Check =============="
size1=100
size2=200
size3=300
size4=400
iterations=25
iterations2=15
iterations3=10

# Function to calculate average
calculate_average() {
    local width=$1
    local height=$2
    local iterations=$3
    local sum=0
    
    echo "Test ${width}x${height} (${iterations} runs):"
    
    for i in $(seq 1 $iterations); do
        # Capture time in seconds
        time_taken=$(/usr/bin/time -f "%e" ./maze $width $height 2>&1 > /dev/null)
        sum=$(echo "$sum + $time_taken" | bc)
        echo -n "."  # Progress indicator
    done
    
    # Calculate average
    average=$(echo "scale=4; $sum / $iterations" | bc)
    echo ""
    echo "Average: $average s"
}

echo "=== Square Mazes ==="
calculate_average $size1 $size1 $iterations
echo ""
calculate_average $size2 $size2 $iterations
echo ""
calculate_average $size3 $size3 $iterations2
echo ""
calculate_average $size4 $size4 $iterations3

echo -e "\n============== Non-Square Shapes Test =============="
echo "=== Rectangular Mazes ==="
calculate_average $size1 $size2 $iterations
echo ""
calculate_average $size2 $size3 $iterations
echo ""
calculate_average $size3 $size1 $iterations
echo ""
calculate_average $size2 $size4 $iterations
echo ""
calculate_average $size4 $size2 $iterations
echo ""
calculate_average $size4 $size3 $iterations
echo ""
calculate_average $size2 $size1 $iterations
echo ""
calculate_average $size1 $size4 $iterations

echo -e "\n============== End =============="

