#include <gmime/gmime.h>
#include <glib-object.h>
#include <memory>
#include <string>
#include <stdexcept>

struct GObjectUnref {
	template <typename T>
	void operator()(T * ptr) const noexcept {
		if(ptr != nullptr) {
			g_object_unref(ptr);
		}
	}
};

template <typename T>
using GObjectPtr = std::unique_ptr<T, GObjectUnref>;


struct GFree{
	void operator()(char* ptr) const noexcept
	{
		g_free(ptr);
	}
};

using GCharPtr = std::unique_ptr<char, GFree>;


class GMimeRuntime {
public:
    GMimeRuntime() {
        g_mime_init();
    }

    ~GMimeRuntime() {
        g_mime_shutdown();
    }

    GMimeRuntime(const GMimeRuntime&) = delete;
    GMimeRuntime& operator=(const GMimeRuntime&) = delete;
};


void importEmail(const std::string file_path) {
	GObjectPtr<GMimeStream> stream {
		g_mime_stream_file_open(file_path.c_str(), "r", nullptr)
	};
	if (!stream) {
		throw("Failed to create stream");
	}

	GObjectPtr<GMimeParser> parser {
		g_mime_parser_new_with_stream(stream.get())
	};
	if (!parser){
		throw("Failed to create parser");
	}

	GObjectPtr<GMimeMessage> message {
		g_mime_parser_construct_message(parser.get(), nullptr)
	};
	if (!message) {
		throw("Failed to parse message");
	}

	
}


int main() {
	GMimeRuntime runtime;
	
	importEmail("INBOX_9615.eml");

	return 0;
}
 