# Displayed system statistics

This page goes over which statistics elements are displayed, what they mean and how they're calculated.

### CPU

This is a percentage from 0-100% that displays the average usage from all cores.

### Load

#### Averages

> Displayed as LOAD Avgs [1m] [5m] [15m] in the bar

Load averages measure of the demand for CPU and I/O resources, represented as the average number of processes that are either running or waiting to run over the last 1, 5, and 15 minutes.
In microswaybar, they're divided by CPU logical core count, which produces the following statuses:
Load average < 1.0 = below maximum CPU/I/O throughput
Load average = 1.0 = saturated
Load average > 1.0 = tasks waiting in queue or waiting for I/O operations

#### Ratios

> Displayed as LOAD Ratios [1m/5m] [5m/15m] in the bar

Load ratios show the trend of ratios. There are 2 values: short-term trend, which displays the ratio of 1 min/5 min load averages, and medium-term trend, which displays the ratio of 5 min/15 min load averages.
A ratio > 1.0 indicates a growing load average
A ratio = 1.0 indicates a steady load average
A ratio < 1.0 indicates a decreasing load average

### GPU (AMD only, for now)

This is a percentage from 0-100% that displays the GPU usage.

### MEM (Memory, RAM)

Displayed in percentage (0-100%) and an absolute value in MiB.

