@echo off
echo Building Alpine Docker image...
docker build -t cpp-csv-sorter .

echo.
echo =======================================================
echo Running container with strictly 1 CPU and 10MB RAM...
echo =======================================================
docker run --rm --cpus="1.0" --memory="10m" -v "%cd%:/app/data" cpp-csv-sorter

echo.
echo Sorting process completed! You can check the logs above and the output file in this directory.
