#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "SharpRuntime/Prop.hpp"
#include "SharpRuntime/Storage/StoragePaths.hpp"
#include "System/ArgumentOutOfRangeException.hpp"
#include "System/EventArgs.hpp"
#include "System/EventHandler.hpp"
#include "System/IO/FileNotFoundException.hpp"
#include "System/IO/FileStream.hpp"
#include "System/IO/IsolatedStorage/IsolatedStorageException.hpp"
#include "System/IO/IsolatedStorage/IsolatedStorageFile.hpp"
#include "System/IO/IsolatedStorage/IsolatedStorageFileStream.hpp"
#include "System/IO/MemoryStream.hpp"
#include "System/IO/StreamReader.hpp"
#include "System/Math.hpp"
#include "System/Random.hpp"
#include "System/String.hpp"
#include "System/Text/Encoding.hpp"
#include "System/Text/StringBuilder.hpp"
#include "System/TimeSpan.hpp"

namespace
{
    int failures = 0;

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            ++failures; \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " #condition "\n"; \
        } \
    } while (false)

    template <typename TException, typename TAction>
    bool Throws(TAction action)
    {
        try
        {
            action();
        }
        catch (const TException&)
        {
            return true;
        }
        return false;
    }

    class Sample
    {
        DDATA(int, Width)
    };

    IDATA(int, Width, Sample)

    void TestProperty()
    {
        Sample sample;
        sample.setWidthProperty(42);
        CHECK(sample.getWidthProperty() == 42);
    }

    void TestString()
    {
        using System::String;
        using Parts = std::vector<std::string>;
        CHECK((String::Split("a,b", ',') == Parts{"a", "b"}));
        CHECK((String::Split("a,,b,", ',') == Parts{"a", "", "b", ""}));
        CHECK((String::Split("", ',') == Parts{""}));
        CHECK(String::StartsWith("Decor: x", "Decor:"));
        CHECK(!String::StartsWith("De", "Decor:"));
        CHECK(String::Format("worlds/world{0}.txt", String::ToString(7, 3)) == "worlds/world007.txt");
    }

    void TestTimeSpan()
    {
        using System::TimeSpan;
        CHECK(TimeSpan::FromSeconds(1.0).getTicksProperty() == 10'000'000);
        CHECK(TimeSpan::FromMilliseconds(50.0) == TimeSpan::FromTicks(500'000));
        CHECK(TimeSpan(500'000).getTotalMillisecondsProperty() == 50.0);
        CHECK(TimeSpan(3) + TimeSpan(4) - TimeSpan(7) == TimeSpan::Zero);
        CHECK(TimeSpan(3) < TimeSpan(4));
        CHECK(Throws<System::ArgumentOutOfRangeException>([] { (void)TimeSpan::FromSeconds(1e30); }));
    }

    void TestRandom()
    {
        System::Random random;
        for (int i = 0; i < 1000; ++i)
        {
            const auto value = random.Next(-10, 10);
            CHECK(value >= -10 && value < 10);
            CHECK(random.Next() >= 0);
        }
        CHECK(random.Next(5, 5) == 5);
        CHECK(Throws<System::ArgumentOutOfRangeException>([&] { (void)random.Next(2, 1); }));
    }

    void TestEventHandler()
    {
        System::EventHandler<System::EventArgs> handler;
        std::string calls;
        handler += [&](System::Object*, const System::EventArgs&) { calls += 'a'; };
        handler += [&](System::Object*, const System::EventArgs&) { calls += 'b'; };
        handler.Raise(nullptr, System::EventArgs::Empty);
        CHECK(calls == "ab");
    }

    void TestText()
    {
        System::Text::StringBuilder builder;
        builder.Append("x=").Append(5).Append(std::string(";"));
        CHECK(builder.ToString() == "x=5;");
        CHECK(builder.Clear().ToString().empty());

        const auto encoding = System::Text::Encoding::UTF8();
        const auto bytes = encoding->GetBytes("Blupi");
        CHECK(encoding->GetString(bytes.data(), 1, 3) == "lup");
    }

    void TestStreams()
    {
        const SharpRuntime::bytecs data[] = {'a', 'b', 'c'};
        System::IO::MemoryStream stream(data, 3);
        CHECK(System::IO::StreamReader(&stream).ReadToEnd() == "abc");
        CHECK(Throws<System::IO::FileNotFoundException>([] { System::IO::FileStream("does-not-exist"); }));
    }

    void TestIsolatedStorage()
    {
        using System::IO::FileMode;
        using System::IO::IsolatedStorage::IsolatedStorageFile;

        const auto root = std::filesystem::current_path() / "test_isolated_storage";
        std::filesystem::remove_all(root);
        SharpRuntime::Storage::StoragePaths::SetIsolatedStorageRootOverride(root);

        const auto store = IsolatedStorageFile::GetUserStoreForApplication();
        CHECK(!store.FileExists("save"));
        CHECK(Throws<System::IO::IsolatedStorage::IsolatedStorageException>(
            [&] { (void)store.OpenFile("save", FileMode::Open); }));

        const SharpRuntime::bytecs data[] = {1, 2, 3, 4};
        {
            auto stream = store.OpenFile("save", FileMode::Create);
            stream.Write(data, 0, 4);
            stream.Close();
        }
        CHECK(store.FileExists("save"));
        {
            auto stream = store.OpenFile("save", FileMode::Open);
            SharpRuntime::bytecs read[4] = {};
            CHECK(stream.getLengthProperty() == 4);
            CHECK(stream.Read(read, 0, 4) == 4);
            CHECK(read[0] == 1 && read[3] == 4);
        }
        store.DeleteFile("save");
        CHECK(!store.FileExists("save"));

        SharpRuntime::Storage::StoragePaths::SetIsolatedStorageRootOverride({});
        std::filesystem::remove_all(root);
    }
}

int main()
{
    TestProperty();
    TestString();
    TestTimeSpan();
    TestRandom();
    TestEventHandler();
    TestText();
    TestStreams();
    TestIsolatedStorage();

    if (failures == 0)
    {
        std::cout << "All dotnet-cpp tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
