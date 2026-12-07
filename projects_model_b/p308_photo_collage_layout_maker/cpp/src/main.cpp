#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine{make_registry(), make_journal()};
    string line;
    while (getline(cin, line)) {
        try {
            Command command = parse_line(line);
            if (command.blank) {
                continue;
            }
            if (command.name == "EXIT" || command.name == "QUIT") {
                if (!command.fields.empty()) {
                    throw ProtocolError(Status::Syntax);
                }
                break;
            }
            vector<string> output;
            if (command.name == "CREATE" || command.name == "PLACE" ||
                command.name == "ADJUST" || command.name == "STYLE" ||
                command.name == "ROLLBACK") {
                output = apply_command(engine, command.name, command.fields);
            } else if (command.name == "FILTER") {
                vector<Photo> selected = select_layers(engine.registry.all_photos(),
                                                       command.fields);
                output.push_back("OK FILTER matched=" + to_string(selected.size()));
                for (const Photo& photo : selected) {
                    output.push_back(render_photo(photo));
                }
            } else if (command.name == "REPORT") {
                require_exact(command.fields, {"template"});
                Template layout = engine.registry.get_template(command.fields.at("template"));
                output.push_back(render_report(layout,
                    engine.registry.photos_for(layout.id)));
            } else {
                throw ProtocolError(Status::Syntax);
            }
            for (const string& text : output) {
                cout << text << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (const exception&) {
            cout << "ERR SYNTAX\n";
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
