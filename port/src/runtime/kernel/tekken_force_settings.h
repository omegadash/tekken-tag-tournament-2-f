#pragma once

namespace tekken_force {
// Re-read at encounter load/reset, so camera tuning does not need a rebuild.
float LoadCameraPullbackPercent();
unsigned LoadClassicProgress();
bool SaveClassicProgress(unsigned progress);
}
