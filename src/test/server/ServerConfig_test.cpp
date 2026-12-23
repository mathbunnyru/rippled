#include <test/jtx/CaptureLogs.h>
#include <test/jtx/Env.h>
#include <test/jtx/envconfig.h>

#include <xrpld/core/Config.h>

#include <xrpl/beast/unit_test/suite.h>
#include <xrpl/config/Constants.h>

#include <memory>
#include <string>

namespace xrpl::test {

// Kept out of Server_test.cpp, which is slow to compile.
class ServerConfig_test : public beast::unit_test::Suite
{
public:
    void
    testBadConfig()
    {
        testcase("Server config - invalid options");
        using namespace test::jtx;

        std::string messages;

        except([&] {
            Env const env{
                *this,
                envconfig([](std::unique_ptr<Config> cfg) {
                    (*cfg).deprecatedClearSection(Sections::kPortRpc);
                    return cfg;
                }),
                std::make_unique<CaptureLogs>(&messages)};
        });
        BEAST_EXPECT(messages.contains("Missing 'ip' in [port_rpc]"));

        except([&] {
            Env const env{
                *this,
                envconfig([](std::unique_ptr<Config> cfg) {
                    (*cfg).deprecatedClearSection(Sections::kPortRpc);
                    (*cfg)[Sections::kPortRpc].set(Keys::kIp, getEnvLocalhostAddr());
                    return cfg;
                }),
                std::make_unique<CaptureLogs>(&messages)};
        });
        BEAST_EXPECT(messages.contains("Missing 'port' in [port_rpc]"));

        except([&] {
            Env const env{
                *this,
                envconfig([](std::unique_ptr<Config> cfg) {
                    (*cfg).deprecatedClearSection(Sections::kPortRpc);
                    (*cfg)[Sections::kPortRpc].set(Keys::kIp, getEnvLocalhostAddr());
                    (*cfg)[Sections::kPortRpc].set(Keys::kPort, "0");
                    return cfg;
                }),
                std::make_unique<CaptureLogs>(&messages)};
        });
        BEAST_EXPECT(!messages.contains("Invalid value '0' for key 'port' in [port_rpc]"));

        except([&] {
            Env const env{
                *this,
                envconfig([](std::unique_ptr<Config> cfg) {
                    (*cfg)[Sections::kServer].set(Keys::kPort, "0");
                    return cfg;
                }),
                std::make_unique<CaptureLogs>(&messages)};
        });
        BEAST_EXPECT(messages.contains("Invalid value '0' for key 'port' in [server]"));

        except([&] {
            Env const env{
                *this,
                envconfig([](std::unique_ptr<Config> cfg) {
                    (*cfg).deprecatedClearSection(Sections::kPortRpc);
                    (*cfg)[Sections::kPortRpc].set(Keys::kIp, getEnvLocalhostAddr());
                    (*cfg)[Sections::kPortRpc].set(Keys::kPort, "8081");
                    (*cfg)[Sections::kPortRpc].set(Keys::kProtocol, "");
                    return cfg;
                }),
                std::make_unique<CaptureLogs>(&messages)};
        });
        BEAST_EXPECT(messages.contains("Missing 'protocol' in [port_rpc]"));

        except([&]  // this creates a standard test config without the server
                    // section
               {
                   Env const env{
                       *this,
                       envconfig([](std::unique_ptr<Config> cfg) {
                           cfg = std::make_unique<Config>();
                           cfg->overwrite(Sections::kNodeDatabase, Keys::kType, "memory");
                           cfg->overwrite(Sections::kNodeDatabase, Keys::kPath, "main");
                           cfg->deprecatedClearSection(Sections::kImportNodeDatabase);
                           cfg->legacy(Sections::kDatabasePath, "");
                           cfg->setupControl(true, true, true);
                           (*cfg)[Sections::kPortPeer].set(Keys::kIp, getEnvLocalhostAddr());
                           (*cfg)[Sections::kPortPeer].set(Keys::kPort, "8080");
                           (*cfg)[Sections::kPortPeer].set(Keys::kProtocol, "peer");
                           (*cfg)[Sections::kPortRpc].set(Keys::kIp, getEnvLocalhostAddr());
                           (*cfg)[Sections::kPortRpc].set(Keys::kPort, "8081");
                           (*cfg)[Sections::kPortRpc].set(Keys::kProtocol, "http,ws2");
                           (*cfg)[Sections::kPortRpc].set(Keys::kAdmin, getEnvLocalhostAddr());
                           (*cfg)[Sections::kPortWs].set(Keys::kIp, getEnvLocalhostAddr());
                           (*cfg)[Sections::kPortWs].set(Keys::kPort, "8082");
                           (*cfg)[Sections::kPortWs].set(Keys::kProtocol, "ws");
                           (*cfg)[Sections::kPortWs].set(Keys::kAdmin, getEnvLocalhostAddr());
                           return cfg;
                       }),
                       std::make_unique<CaptureLogs>(&messages)};
               });
        BEAST_EXPECT(messages.contains("Required section [server] is missing"));

        except([&]  // this creates a standard test config without some of the
                    // port sections
               {
                   Env const env{
                       *this,
                       envconfig([](std::unique_ptr<Config> cfg) {
                           cfg = std::make_unique<Config>();
                           cfg->overwrite(Sections::kNodeDatabase, Keys::kType, "memory");
                           cfg->overwrite(Sections::kNodeDatabase, Keys::kPath, "main");
                           cfg->deprecatedClearSection(Sections::kImportNodeDatabase);
                           cfg->legacy(Sections::kDatabasePath, "");
                           cfg->setupControl(true, true, true);
                           (*cfg)[Sections::kServer].append(Sections::kPortPeer);
                           (*cfg)[Sections::kServer].append(Sections::kPortRpc);
                           (*cfg)[Sections::kServer].append(Sections::kPortWs);
                           return cfg;
                       }),
                       std::make_unique<CaptureLogs>(&messages)};
               });
        BEAST_EXPECT(messages.contains("Missing section: [port_peer]"));
    }

    void
    run() override
    {
        testBadConfig();
    }
};

BEAST_DEFINE_TESTSUITE(ServerConfig, server, xrpl);

}  // namespace xrpl::test
