#include <string>
#include <hpt/io/InputSource.hpp>

using std::string;

namespace hpt::io {

class SimSource : public InputSource {
public:
    SimSource(string filePath);
    DataBatch read_available() override;
    ~SimSource();
};

} // namespace hpt::io
