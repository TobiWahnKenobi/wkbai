// wkbre2 - WK Engine Reimplementation
// (C) 2021 AdrienTD
// Licensed under the GNU General Public License 3

#include "ServerDebugger.h"
#include "../Localization.h"
#include "../server.h"
#include "../imgui/imgui.h"
#include "../gameset/gameset.h"
#include "../file.h"
#include "../terrain.h"
#include "../platform.h"

void ServerDebugger::draw() {
	static std::vector<std::string> savegameList;
	static int selsavegame = 0;
	if (savegameList.empty()) {
		ListFiles("Save_Games", &savegameList);
	}

	ImGui::Begin(TrId("dev.server-messages", "Server messages").c_str());
	//ImGui::ListBoxHeader("Savegame");
	//ImGui::Selectable("abc");
	//ImGui::ListBoxFooter();
	ImGui::ListBox("Savegame", &selsavegame, [](void *data, int idx, const char **out_text) -> bool {*out_text = ((std::vector<std::string>*)data)->at(idx).c_str(); return true; }, &savegameList, (int)savegameList.size());
	if (ImGui::Button(TrId("dev.load-save", "Load save").c_str())) {
		server->loadSaveGame(std::string("Save_Games\\").append(savegameList[selsavegame]).c_str()); //("Save_Games\\heymap.sav");
	}
	for (const std::string &str : server->chatMessages)
		ImGui::Text("%s", str.c_str());
	ImGui::End();

	ImGui::Begin(TrId("dev.server-object-tree", "Server Object Tree").c_str());
	const auto walkOnObj = [this](const auto &walkOnObj, ServerGameObject *obj) -> void {
		bool b = ImGui::TreeNodeEx(obj, ImGuiTreeNodeFlags_DefaultOpen | (obj->children.empty() ? ImGuiTreeNodeFlags_Leaf : 0), "%i: %s \"%s\"", obj->id, Tags::GAMEOBJCLASS_tagDict.getStringFromID(obj->blueprint->bpClass), obj->blueprint->name.c_str());
		if (ImGui::IsItemClicked())
			selectedObject = obj;
		if (b) {
			for (auto typechildren : obj->children)
				for (CommonGameObject* child : typechildren.second)
					walkOnObj(walkOnObj, (ServerGameObject*)child);
			ImGui::TreePop();
		}
	};
	if (server->getLevel())
		walkOnObj(walkOnObj, server->getLevel());
	else
		ImGui::Text("%s", Tr("dev.no-level-loaded", "No level loaded").c_str());
	ImGui::End();

	ImGui::Begin(TrId("dev.server-object-properties", "Server Object Properties").c_str());
	if (selectedObject) {
		ServerGameObject *sel = selectedObject;
		ImGui::Text("%s %i, %p", Tr("dev.object", "Object").c_str(), sel->id, sel);

		if (ImGui::Button(TrId("dev.debug", "Debug").c_str())) {
			__debugbreak();
		}

		Vector3 newpos = sel->position, newori = sel->orientation;
		if(ImGui::DragFloat3(TrId("dev.position", "Position").c_str(), &newpos.x))
			sel->setPosition(newpos);
		if(ImGui::DragFloat2("Orientation", &newori.x))
			sel->setOrientation(newori);

		ImGui::TextUnformatted(Tr("dev.subtype", "Subtype: {subtype}, appearance: {appearance}", { { "subtype", std::to_string(sel->subtype) }, { "appearance", std::to_string(sel->appearance) } }).c_str());
		
		if (ImGui::CollapsingHeader(TrId("dev.items-2", "Items").c_str())) {
			for (auto& item : sel->items)
				if (item.first != -1)
					ImGui::BulletText("\"%s\": %f", server->gameSet->items.names.getString(item.first).c_str(), item.second);
		}

		auto listAssociations = [&](const decltype(ServerGameObject::associates)& ascMap) {
			for (auto& [tag, objList] : ascMap) {
				if (!objList.empty()) {
					std::string str = server->gameSet->associations.names.getString(tag);
					str += ':';
					for (const auto& ref : objList) {
						if (auto* obj = ref.get()) {
							str += ' ';
							str += std::to_string(obj->id);
						}
					}
					ImGui::TextUnformatted(str.c_str());
				}
			}
			};
		if (ImGui::CollapsingHeader(TrId("dev.associates", "Associates").c_str())) {
			listAssociations(sel->associates);
		}
		if (ImGui::CollapsingHeader(TrId("dev.associators", "Associators").c_str())) {
			listAssociations(sel->associators);
		}

		if (ImGui::CollapsingHeader(TrId("dev.orders", "Orders").c_str())) {
			if (ImGui::Button(TrId("dev.add", "Add").c_str())) {
				ImGui::OpenPopup("AddNewOrder");
			}
			if (ImGui::BeginPopup("AddNewOrder")) {
				for (auto& it : server->gameSet->orders.names.str2idMap) {
					if (ImGui::Selectable(it.first.c_str())) {
						sel->orderConfig.addOrder(&server->gameSet->orders[it.second]);
					}
				}
				ImGui::EndPopup();
			}
			for (auto& order : sel->orderConfig.orders) {
				if (ImGui::TreeNode(&order, "Order %i s%i: %s", order.id, order.state, server->gameSet->orders.names.getString(order.blueprint->bpid).c_str())) {
					if (ImGui::Button(TrId("dev.break-there", "Break there").c_str())) {
						__debugbreak();
					}
					for (auto& task : order.tasks) {
						if (ImGui::TreeNode(task.get(), "Task %i s%i: %s", task->id, task->state, server->gameSet->tasks.names.getString(task->blueprint->bpid).c_str())) {
							ImGui::TreePop();
						}
					}
					ImGui::TreePop();
				}
			}
			if (ImGui::Button(TrId("dev.move-to-center", "Move to center").c_str())) {
				sel->startMovement(Vector3((float)(server->terrain->width - 2 * server->terrain->edge), 0.0f, (float)(server->terrain->height - 2 * server->terrain->edge)) * 5.0f);
			}
			ImGui::SameLine();
			if (ImGui::Button(TrId("dev.stop-movement", "Stop movement").c_str())) {
				sel->stopMovement();
			}
		}
	}
	else
		ImGui::Text("%s", Tr("dev.no-object-selected", "No object selected.").c_str());
	ImGui::End();

	static bool showTilesWnd = false;
	ImGui::Begin(TrId("dev.additional-windows", "Additional windows").c_str());
	ImGui::Checkbox(TrId("dev.tiles", "Tiles").c_str(), &showTilesWnd);
	ImGui::End();

	if (showTilesWnd && server->tiles) {
		ImGui::Begin(TrId("dev.tiles", "Tiles").c_str(), &showTilesWnd, ImGuiWindowFlags_HorizontalScrollbar);
		int X, Z;
		std::tie(X, Z) = server->terrain->getNumPlayableTiles();
		static constexpr float rectsize = 8.0f;
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 scr = ImGui::GetCursorScreenPos();
		//drawList->PrimReserve(6 * X * Z, 4 * X * Z);
		for (int z = Z-1; z >= 0; z--) {
			int y = Z - 1 - z;
			for (int x = 0; x < X; x++) {
				uint32_t color = server->tiles[z * X + x].building.getFrom<Server>() ? (server->tiles[z * X + x].buildingPassable ? 0xFFFFFF00 : 0xFFFF00FF) : 0xFF00FFFF;
				auto p1 = ImVec2(scr.x + x * rectsize, scr.y + y * rectsize);
				auto p2 = ImVec2(scr.x + (x + 1) * rectsize - 1, scr.y + (y + 1) * rectsize - 1);
				if (ImGui::IsRectVisible(p1, p2))
					drawList->AddRectFilled(p1, p2, color);
			}
		}
		ImGui::Dummy(ImVec2(X * rectsize, Z * rectsize));
		ImGui::End();
	}

	server->timeManager.imgui();
}