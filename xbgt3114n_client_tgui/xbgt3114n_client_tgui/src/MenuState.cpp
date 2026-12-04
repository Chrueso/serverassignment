#include "MenuState.h"
#include "PacketType.h"
#include "GameState.h"
#include "Style.h"
#include "Sfx.h"

MenuState::MenuState(StateMachine& machine, sf::RenderWindow& window, bool replace)
	: BaseState{ machine, window, replace }, gui(window)
{
	gui.loadWidgetsFromFile("../assets/form_menu.txt");
	Style::apply(gui);

	auto titleLabel = gui.get<tgui::Label>("TitleLabel");
	titleLabel->getRenderer()->setTextColor(tgui::Color::White);
	titleLabel->getRenderer()->setTextOutlineColor(tgui::Color(30, 80, 150));
	titleLabel->getRenderer()->setTextOutlineThickness(4);
	statusLabel = gui.get<tgui::Label>("MenuStatus");

	creditsPanel = gui.get<tgui::Panel>("CreditsPanel");
	gui.get<tgui::Label>("CreditsText")->setText(
		"XBGT3114N Data Communications & Networking\n"
		"Assignment 3\n\n"
		"Client: Ng Ee Xuan\n"
		"Server: Christopher Gan Yu Hang\n\n"
		"UI art & sounds: Kenney (kenney.nl)\n"
		);
	gui.get<tgui::Button>("CreditsButton")->onPress([this] {
		creditsPanel->setVisible(true);
		creditsPanel->moveToFront();
	});
	gui.get<tgui::Button>("CloseCreditsButton")->onPress([this] { creditsPanel->setVisible(false); });

	panel = gui.get<tgui::Panel>("LoginPanel");
	panel->getRenderer()->setPadding({ 12, 12, 12, 12 });
	nameBox = gui.get<tgui::EditBox>("UsernameBox");
	portBox = gui.get<tgui::EditBox>("PortBox");
	ipBox1 = gui.get<tgui::EditBox>("IPBox1");
	ipBox2 = gui.get<tgui::EditBox>("IPBox2");
	ipBox3 = gui.get<tgui::EditBox>("IPBox3");
	ipBox4 = gui.get<tgui::EditBox>("IPBox4");
	loginButton = gui.get<tgui::Button>("LoginButton");

	ipBox1->setText("127");
	ipBox2->setText("0");
	ipBox3->setText("0");
	ipBox4->setText("1");
	portBox->setText("53000");

	nameBox->onTextChange(&MenuState::onInputBoxChanged, this);
	portBox->onTextChange(&MenuState::onInputBoxChanged, this);
	ipBox1->onTextChange(&MenuState::onInputBoxChanged, this);
	ipBox2->onTextChange(&MenuState::onInputBoxChanged, this);
	ipBox3->onTextChange(&MenuState::onInputBoxChanged, this);
	ipBox4->onTextChange(&MenuState::onInputBoxChanged, this);
	loginButton->setEnabled(false);

	loginButton->onPress(&MenuState::onLoginPress, this);
}

void MenuState::onInputBoxChanged()
{
	// forces some login requirement before allowing join
	// this is client-sided, so server technically should recheck
	// in this case, only allow join button if name length is at least 4
	bool ipFilled = ipBox1->getText().size() > 0 && ipBox2->getText().size() > 0 && ipBox3->getText().size() > 0 && ipBox4->getText().size() > 0;
	bool portFilled = portBox->getText().size() > 0;
	bool nameFilled = nameBox->getText().size() >= 4;
	loginButton->setEnabled(ipFilled && portFilled && nameFilled);
}

void MenuState::onLoginPress()
{
	panel->setVisible(false);

	// for now, immediately go to next scene
	// in proper implementation, you should:
	// 1. get network manager from network locator
	// 2. try to connect to the ip:port
	// 3. send client join request
	// 4. handle packet receive via subscription (see below)
	//    and switch scene if successfully join.

	auto& nm = NetworkLocator::get();
	sf::IpAddress ip(
		std::stoi(ipBox1->getText().toStdString()),
		std::stoi(ipBox2->getText().toStdString()),
		std::stoi(ipBox3->getText().toStdString()),
		std::stoi(ipBox4->getText().toStdString())
	);

	unsigned short pot = std::stoi(portBox->getText().toStdString());

	if (nm.connect(ip, pot)) {
		std::cout << "Connected to server" << std::endl;
		statusLabel->getRenderer()->setTextColor(Style::Event);
		statusLabel->setText("Joining server...");
		std::string name = nameBox->getText().toStdString();
		nm.setPlayerName(name);
		sf::Packet outPacket;

		outPacket << PacketType::ClientJoinRequest << name << false;
		nm.sendPacket(outPacket);
	
	}
	else {
		std::cout << "Error" << std::endl;
		panel->setVisible(true);
		statusLabel->getRenderer()->setTextColor(Style::Bad);
		statusLabel->setText("Could not connect to the server");
		Sfx::play("error");
	}

	
}

void MenuState::handlePacket(sf::Packet& packet)
{

	PacketType type;
	packet >> type;

	switch (type) {
	case PacketType::ServerJoinResponse:
		std::cout << "Server accepted" << std::endl;
		int clientId;
		packet >> clientId;
		NetworkLocator::get().setClientId(clientId);
		m_next = StateMachine::build<GameState>(m_machine, m_window, true);
		break;
	case PacketType::ServerJoinRejected:
		std::cout << "Server rejected" << std::endl;
		panel->setVisible(true);
		statusLabel->getRenderer()->setTextColor(Style::Bad);
		statusLabel->setText("Server is full, try again later");
		Sfx::play("error");
		break;
	}
	

}

void MenuState::activate()
{
	// needed for base state to subscribe to network manager
	// for handlePacket to be triggered when receiving packets
	BaseState::activate();
}

void MenuState::pause() {}

void MenuState::resume() {}

void MenuState::handleEvent(sf::Event event)
{
	// needed otherwise any interactions on gui elements
	// are ignored
	gui.handleEvent(event);
}

void MenuState::update(sf::Time deltaTime)
{
}

void MenuState::draw()
{
	Style::drawBackground(m_window);
	gui.draw();
}