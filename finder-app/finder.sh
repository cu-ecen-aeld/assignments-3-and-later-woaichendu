#!/bin/sh

# Check number of arguments
if [ $# -ne 2 ]
then
    echo "Error: Two arguments are required."
    exit 1
fi

filesdir="$1"
searchstr="$2"

# Check if filesdir exists and is a directory
if [ ! -d "$filesdir" ]
then
    echo "Error: $filesdir is not a directory."
    exit 1
fi

# Count regular files
filecount=$(find "$filesdir" -type f | wc -l)

# Count matching lines
matchcount=$(grep -r "$searchstr" "$filesdir" 2>/dev/null | wc -l)

echo "The number of files are $filecount and the number of matching lines are $matchcount"

exit 0
